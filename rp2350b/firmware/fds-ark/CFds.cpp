
#include <cstdint>
#include <stdio.h>
#include <memory.h>
#include <hardware/clocks.h>	 // set_sys_clock_khz(), clk_sys
#include "pico/multicore.h"
#include "debug.h"
#include "fds-ark.pio.h"
#include "CFds.h"
#include "def_gpio.h"
#include "fdsfat.h"
#include "global.h"
#include "sdfat.h"
#include "fds_block_struct.h"

/**
 * コンストラクタ
 */
CFds::CFds()
{
	initMfmTables();
	return;
}

/**
 * デストラクタ
 */
CFds::~CFds()
{
	return;
}

uint16_t CFds::encodeCellBit(const uint8_t beforeBit, const int byteIndex)
{
	uint8_t lastBit = beforeBit; 
	uint32_t encoded = 0;
	for (int t = 0; t <= 7; ++t) {
		const uint8_t b = (byteIndex >> t) & 1;
		const uint8_t dataCell = b;
		const uint8_t clockCell = ((b == 0 && lastBit == 0) ? 1 : 0);
		encoded = (encoded << 2) | (clockCell << 1) | dataCell;
		lastBit = b;
	}
	return (uint16_t)encoded;
}

/**
 * モーターの回転をONする
 */
void CFds::startMotor()
{
	gpio_put(GP_FDS_MTON_n, 	0);
	gpio_put(GP_FDS_MTSTOP_n, 	1);
	return;
}

/**
 * モーターの回転をOFFする（即座には止まらない）
 */
void CFds::stopMotor()
{
	gpio_put(GP_FDS_MTON_n, 		1);
	//gpio_put(GP_FDS_MTSTOP_n, 	1);
	return;
}

/**
 * モーターの回転をOFFする（即座に止まらせる）
 */
void CFds::stopMotorImmediately()
{
	gpio_put(GP_FDS_MTON_n, 	1);
	gpio_put(GP_FDS_MTSTOP_n, 	0);
	return;
}

/**
 *  m_cntWidth_H, m_cntWidth_Lを０クリアする
 */
void CFds::initCntWidth()
{
	for( int t = 0; t < GAPS_NUM; ++t){
		m_cntWidth_L[t] = 0;
		m_cntWidth_H[t] = 0;
		m_cntWidth_L_NoSync[t] = 0;
		m_cntWidth_H_NoSync[t] = 0;
	}
	return;
}

/**
 * 書込み地とビットセルの対応テーブルを事前に制しえする
 */
void CFds::initMfmTables()
{
    for (int byteIndex = 0; byteIndex <= 255; ++byteIndex) {
		m_tableMfmLast_0[byteIndex] = encodeCellBit(0, byteIndex);
		m_tableMfmLast_1[byteIndex] = encodeCellBit(1, byteIndex);
    }
}

/**
 * 読み込みのためのPIO準備と動作開始
 */
void CFds::SetupPioForRead()
{
	FDS_READ_CTRL &c = m_ctrlRead;

	// ワークエリアの準備
	c.PIO_R = pio1;

	// PIOの準備
	pio_set_gpio_base(c.PIO_R, 16);	// ←pio_add_programの前で行うこと。
	c.smFds = pio_claim_unused_sm( c.PIO_R, true );
	c.adFds = pio_add_program( c.PIO_R, &mfm_edge_counter_program );
	c.confFds = mfm_edge_counter_program_get_default_config(c.adFds);
	mfm_edge_counter_program_init(
		c.PIO_R, c.smFds ,c.adFds, c.confFds, GP_FDS_RDDT);
	return;
}

void CFds::DesetupPioForRead()
{
	FDS_READ_CTRL &c = m_ctrlRead;
	pio_sm_set_enabled(c.PIO_R, c.smFds, false);
	pio_sm_unclaim(c.PIO_R, c.smFds);
	pio_remove_program(c.PIO_R, &mfm_edge_counter_program, c.adFds);
	c.smFds = 0;
	c.adFds = 0;
	return;
}

void CFds::ResetDrive()
{
	gpio_put(GP_FDS_MTON_n, 	1);
	gpio_put(GP_FDS_MTSTOP_n, 	0);
	sleep_ms(300);
	gpio_put(GP_FDS_MTSTOP_n, 	1);
	return;
}

/**
 * 書込みのためのPIO準備と動作開始
 */
void CFds::SetupPioForWrite()
{
	// ワークエリアの準備
	FDS_WRITE_CTRL &c = m_ctrlWrite;
	c.PIO_WRITE = pio1;
	c.lastDataBit = 0;

	// PIOの準備
	pio_set_gpio_base(c.PIO_WRITE, 16);	// ←pio_add_programの前で行うこと。
	c.adFds = pio_add_program( c.PIO_WRITE, &mfm_cell_encoder_program );
	c.smFds = pio_claim_unused_sm( c.PIO_WRITE, true );
	mfm_cell_encoder_program_init(
		c.PIO_WRITE, c.smFds ,c.adFds, GP_FDS_WRDT);
	return;
}

void CFds::DesetupPioForWrite()
{
	FDS_WRITE_CTRL &c = m_ctrlWrite;
	pio_sm_set_enabled(c.PIO_WRITE, c.smFds, false);
	pio_sm_unclaim(c.PIO_WRITE, c.smFds);
	pio_remove_program(c.PIO_WRITE, &mfm_cell_encoder_program, c.adFds);
	c.smFds = 0;
	c.adFds = 0;
	return;
}

uint32_t CFds::UpdateCrc32()
{
	auto *p = reinterpret_cast<FDS_SIDE_STR *>(m_Buff.bin);
	auto len = reinterpret_cast<std::uintptr_t>(&p->crc32) - reinterpret_cast<std::uintptr_t>(p);
	p->crc32 = m_Crc32.Batch(m_Buff.bin, len);
	return p->crc32;
}

bool CFds::CheckCrc32()
{
	auto *p = reinterpret_cast<FDS_SIDE_STR *>(m_Buff.bin);
	auto len = reinterpret_cast<std::uintptr_t>(&p->crc32) - reinterpret_cast<std::uintptr_t>(p);
	auto crc32 = m_Crc32.Batch(m_Buff.bin, len);
	return (crc32 == p->crc32) ? true : false;
}

bool CFds::CheckCrc32(const uint32_t crc32)
{
	auto *p = reinterpret_cast<FDS_SIDE_STR *>(m_Buff.bin);
	return (crc32 == p->crc32) ? true : false;
}

void CFds::ZeroFillFatWorkBuff()
{
	auto *p = reinterpret_cast<FDS_SIDE_STR *>(m_Buff.bin);
	memset(p, 0, sizeof(FDS_SIDE_STR));
	return;
}

void CFds::InitFatWorkBuff()
{
	auto *p = reinterpret_cast<FDS_SIDE_STR *>(m_Buff.bin);
	t_InitFdsSideStr(p);
	return;
}

void CFds::WriteDiskCard()
{
	startMotor();

	while(gpio_get(GP_FDS_READY_n)==0);	// 非READYを待つ
	while(gpio_get(GP_FDS_READY_n)!=0);	// READYを待つ(==0を待つ）

	gpio_put(GP_FDS_WR_n, 0);

	// 
	for (int t = 0; t < 3600/2; ++t) {
    	Write2bytesToPio(0, 0);
	}
   	Write2bytesToPio(0x00, 0x80);
	//
	const int WRITE_SIZE = (int)sizeof(FDS_SIDE_STR);
	for( int t = 0; t < WRITE_SIZE; )	{
		const uint8_t f1 = m_Buff.bin[t++];
		const uint8_t f2 = m_Buff.bin[t++];
    	Write2bytesToPio(f1, f2);
	}

	gpio_put(GP_FDS_WR_n, 1);

	stopMotor();

	return;
}

/**
 * 2バイトの生データを変調し、PIOのFIFOに渡す
 * 猶予時間は約166μs（83μs×2）
 */
void CFds::Write2bytesToPio(const uint8_t byte1, const uint8_t byte2)
{
	// 1バイト目の処理（m_ctrlWrite.lastDataBit に応じてテーブルを切り替える）
	const uint16_t mfm1 = (m_ctrlWrite.lastDataBit == 0) ? m_tableMfmLast_0[byte1] : m_tableMfmLast_1[byte1];
	// 1バイト目の「最後のビット」を抽出（Bit 0 がデータセル）
	const uint8_t last_bit_of_byte1 = (byte1 >> 7) & 1;

	// 2バイト目の処理
	const uint16_t mfm2 = (last_bit_of_byte1 == 0) ? m_tableMfmLast_0[byte2] : m_tableMfmLast_1[byte2];
	// 次回のために、2バイト目の最後のビットをグローバルに保存
	m_ctrlWrite.lastDataBit = (byte2 >> 7)  & 1;

	// 2つの16ビットを結合して32ビット（32セル分）のデータにする
	// 先行するバイト1が上位ビット（OSRから先にoutされる側）にくるように配置
	uint32_t pio_data = ((uint32_t)mfm1 << 16) | mfm2;
	// PIOのTX FIFOが空くまで待って投入
	pio_sm_put_blocking(m_ctrlWrite.PIO_WRITE, m_ctrlWrite.smFds, pio_data);
	return;
}

void CFds::printBinaryDump(const int length, const uint8_t *pBin) const
{
#ifdef FOR_DEBUG_PRINT
	int len = 64;
//	int len = length;
	DML("length = %d\n", len);
	// 
	for(int readIndex = 0; readIndex < len;){
		DML( "%04x: ", readIndex);
		for(int x = 0; x < 16; ++x){
			DML( "%02x ", pBin[readIndex+x] );
		}
		for(int x = 0; x < 16; ++x){
			int c = pBin[readIndex+x];
			int ch = (32 <= c && c <= 127) ? c : '.';
			DML( "%c", ch );
		}
		DML( "\n");
		readIndex += 16;
	}
	// 
#endif
	return;
}

void CFds::printWidths(const uint32_t *pL, const uint32_t *pH, const uint32_t *pLNS, const uint32_t *pHNS) const
{
#if defined(FOR_DEBUG_PRINT) && defined(FOR_PRINT_WIDTHS)
	for( int t = 0; t < 300; ++t){
		DML("%d\t%d\t%d\t\t%d\t%d\n", t, pLNS[t], pHNS[t], pL[t], pH[t]);
	}
#endif
	return;
}

/**
 * ディスカードから読み出す
 */
bool CFds::ReadDiskCard(uint32_t *pCrc32)
{
#ifdef FDS_DUMPER
	const int READ_SIZE = (int)sizeof(m_Buff.bin);
#else
	const int READ_SIZE = (int)sizeof(FDS_SIDE_STR) - (sizeof(FDS_SECTOR) * (FDS_TAILS_SECTOR_NUM));
#endif
	auto &c = m_ctrlRead;
	auto &b = c.builder;

	b.Start(m_Buff.bin, READ_SIZE, READ_SIZE-sizeof(uint32_t/*CRC32*/) );
	startMotor();

	// 非READYを待つ
	while(gpio_get(GP_FDS_READY_n)==0);

	bool bOK = readFds(c.PIO_R, c.smFds, READ_SIZE);

	stopMotor();

	// 
	printBinaryDump(b.GetByteLen(), b.GetPtrBuffer());
	printWidths(m_cntWidth_L, m_cntWidth_H, m_cntWidth_L_NoSync, m_cntWidth_H_NoSync);

	if( pCrc32 != nullptr )
		*pCrc32 = (bOK) ? b.GetCRC32() : 0;

	return bOK;
}

/**
 * CRC32をチェックする（読み出しデータはバッファには書き込まない）
 */
uint32_t CFds::CheckCRC32ReadDiskCard()
{
	const int READ_SIZE = (int)sizeof(FDS_SIDE_STR) - (sizeof(FDS_SECTOR) * (FDS_TAILS_SECTOR_NUM));
	auto &c = m_ctrlRead;
	auto &b = c.builder;
	b.Start(nullptr, READ_SIZE, READ_SIZE-sizeof(uint32_t/*CRC32*/) );
	startMotor();
	readFds(c.PIO_R, c.smFds, READ_SIZE);
	stopMotor();
	return b.GetCRC32();
}

/**
 * パルス間隔（カウント値）を受け取ってビットにデコードする
 */
bool CFds::decodeMfmPulse(const int cntLow, const int cntHigh)
{
	enum {T1, T1_5, T2, TE} t_type;
	const int cnt = cntLow + cntHigh;
    if (85 <= cnt && cnt <= 125) {
        t_type = T1;
    } else if (135 <= cnt && cnt <= 175) {
        t_type = T1_5;
    } else if (185 <= cnt && cnt <= 230) {
        t_type = T2;
    } else {
        // どれにも属さない場合はデータの歪み・エラー
		// うーん、どうしようね、、、
		// DML("Invalid pulse width: %d-%d\n", cnt, cntHigh);
        return false;
    }

    // 直前のビット状態（m_ctrlRead.lastBit）と T の種類に応じて次のビットを確定させる
	auto &b = m_ctrlRead.builder;
    if (b.GetLastBit() == 1) {
        if (t_type == T1) {
			b.PushBitON();
        }
		else if (t_type == T1_5) {
            b.PushBitOFF();
            b.PushBitOFF();
        }
		else if (t_type == T2) {
            b.PushBitOFF();
            b.PushBitON();
        }
    }
	else {
        if (t_type == T1) {
            b.PushBitOFF();
        }
		else if (t_type == T1_5) {
            b.PushBitON();
        }
		else if (t_type == T2) {
            b.PushBitOFF();
            b.PushBitOFF();
        }
    }
	if( b.IsSyncFlawedPremise() ) {
		b.ResetSyncFlawedPremise();
		b.InvertLastBit();
	}
	return true;
}

bool CFds::readFds(PIO pio, uint sm, const int readSize)
{
	uint32_t oldReady_n = 0;
	uint32_t custody = 0;       // 異常幅のパルスを無視するときその幅を次回検出分に加えるようにする
	auto &ctrl= m_ctrlRead;
	auto &b = ctrl.builder;
#ifdef FDS_DUMPER
	m_PIndexPsram = 0;
#else
	int tryCnt = 0;;
#endif
 	b.Restart();
	for(;;){
		if( gpio_get(GP_FDS_MEDIASET_n) != 0 ){
			DML("Diskcard was removed.\n"); 
			return false;
		}

		uint32_t nowReady_n = gpio_get(GP_FDS_READY_n);

		// READYがONのときLEDを点灯する
		gpio_put(GP_PICO_LED, (nowReady_n==0) ? 1 : 0);

		// READY が on から off した時の動作
		//	最初から読み直すようパラメータを初期化する
		if( oldReady_n == 0 && nowReady_n == 1 ) {
			// ヘッドが終端に達したので、PIO SMを停止し、初期化しなおす
			pio_sm_set_enabled(ctrl.PIO_R, ctrl.smFds, false);
			pio_sm_init(ctrl.PIO_R, ctrl.smFds, ctrl.adFds, &ctrl.confFds);
#ifdef FDS_DUMPER
			DML("DUMPER> GetByteLen=%d, m_PIndexPsram=%d\n", b.GetByteLen(), m_PIndexPsram);
			if( 0 < b.GetByteLen() ){
				const auto *pDiskInfo = reinterpret_cast<FDS_BLOCK_DISKINFO*>(b.GetPtrBuffer());
				bool bResult = false;
				bResult |= (0 == memcmp(pDiskInfo->Sign, "*NINTENDO-HVC*", sizeof(pDiskInfo->Sign))) ? true : false;
				bResult |= (0 == memcmp(pDiskInfo->Sign, "*NINTENDO-HvC*", sizeof(pDiskInfo->Sign))) ? true : false;
				if( bResult ){
					const uint8_t sideNum = (pDiskInfo->SideNumber==0)?'1':'2';
					const uint8_t actSideAB = (pDiskInfo->ActualDiskSide==0)?'A':'B';
					const uint8_t gameType = pDiskInfo->GameType;

					char pSign[15];
					memset(pSign, 0, sizeof(pDiskInfo->Sign));
					memcpy(pSign, pDiskInfo->Sign, sizeof(pDiskInfo->Sign));
					DML("DUMPER> Found, \"%s\",SideNumber:%c, ActualDiskSide:%c\n", pSign, sideNum, actSideAB);

					char pFilePath[8+1+3+1];
					if( gameType == ' ' ){
						sprintf(pFilePath, "%c%c%c-%c.RAW",	pDiskInfo->GameName[0], pDiskInfo->GameName[1], pDiskInfo->GameName[2],	actSideAB);
					}
					else{
						sprintf(pFilePath, "%c%c%c%c-%c.RAW",	pDiskInfo->GameName[0], pDiskInfo->GameName[1], pDiskInfo->GameName[2], gameType, actSideAB);
					}
					const int fsize = m_PIndexPsram*4;
					stopMotor();
					DML("DUMPER> File write to \"%s\"(%dbytes) sd-card.\n", pFilePath, fsize);
					sd_fatWriteFileTo(pFilePath, (const char*)g_pPSRAM, fsize );
					break;
				}
				else {
					DML("DUMPER> ****** Read fail... ****** \n");
					printBinaryDump(b.GetByteLen(), b.GetPtrBuffer());
				}
			}
#else
			if( 2 <= ++tryCnt )	{// 1～2回試して読めなかった場合は終了する
				DML("Read disk fail.\n");
				return false;
			}
#endif
			// パルス幅の記録を初期化
			initCntWidth();
		}
		else if( oldReady_n == 1 && nowReady_n == 0 ) {
			// ヘッドが始端に戻ったので、PIO SMを有効化にし読み込みを開始する
			pio_sm_set_enabled(ctrl.PIO_R, ctrl.smFds, true);
		 	b.Restart();
#if !defined(FDS_DUMPER)
			busy_wait_us(500);	// RAEDY ON になってからしばらく待つ
#endif
#ifdef FDS_DUMPER
			m_PIndexPsram = 0;
			DML("DUMPER> Start Dumping.\n");
#endif
		}

		oldReady_n = nowReady_n;
		if( nowReady_n != 0 )
			continue;

		if (2 <= pio_sm_get_rx_fifo_level(ctrl.PIO_R, ctrl.smFds)) {
			const uint32_t rawLowWidth   = pio_sm_get(ctrl.PIO_R, ctrl.smFds);
			const uint32_t rawHighWidth  = pio_sm_get(ctrl.PIO_R, ctrl.smFds);
			// 0が来たらPIO側でのタイムアウト（無信号）
			if (rawLowWidth  == 0 || rawHighWidth  == 0) {
				DML("Timeout detected. L:%d,H:%d\n", rawLowWidth, rawHighWidth );
				return false;
			}

			// 0xFFFFFFFF(初期値) からの引き算で、純粋な「経過カウント数」を割り出す
			// 20MHz駆動時、1カウント＝0.1μs（2サイクル分）に相当
			const uint32_t low_counts	= 0xFFFFFFFF - rawLowWidth;
			const uint32_t high_counts	= 0xFFFFFFFF - rawHighWidth;

		    if ( b.IsSyncLocking() ) {
				if( high_counts < GAPS_NUM )
					m_cntWidth_H_NoSync[high_counts]++;
				if( low_counts < GAPS_NUM )
					m_cntWidth_L_NoSync[low_counts+high_counts]++;
			}
			else {
				if( b.GetByteLen() < b.GetBuffSize() ){
					if( high_counts < GAPS_NUM )
						m_cntWidth_H[high_counts]++;
					if( low_counts < GAPS_NUM )
						m_cntWidth_L[low_counts+high_counts]++;
				}
			}
			// ヒゲノイズの除去（6us未満を無視）
			if (high_counts < MIN_VALID_PULSE_WIDTH) {
				custody += high_counts + low_counts;
				continue;
			}
			// あとはこの low_counts を使って1T/1.5T/2Tのデコードへ進む
			if( !decodeMfmPulse(low_counts+custody, high_counts) ){
				// do nothing
			}

#ifdef FDS_DUMPER
			g_pPSRAM[m_PIndexPsram++] = low_counts+custody;
			g_pPSRAM[m_PIndexPsram++] = high_counts;
#endif
			custody = 0;
		}
#if !defined(FDS_DUMPER)
		if( b.IsComplete() ){
			break;
		}
#endif
	}
	return true;
}

void CFds::StopMotor()
{
	stopMotorImmediately();
	return;
}

uint8_t *CFds::GetBufferPtr()
{
	return &m_Buff.bin[0];
}

