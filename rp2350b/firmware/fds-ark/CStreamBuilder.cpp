#include <stdio.h>
#include "debug.h"
#include "CStreamBuilder.h"

CStreamBuilder::CStreamBuilder()
{
	m_bSyncLocking = true;
	m_SyncFlawedPremise = false;
	m_pBuffer = nullptr;
	m_SizeBuff = 0;
	m_SizeCrc32Target = 0;
	return;
}

CStreamBuilder::~CStreamBuilder()
{
	// do nothings
	return;
}

void CStreamBuilder::startSampling()
{
	m_BitCnt = 0;
	m_BitBuild = 0;
	m_Crc32.StartStream();
	return;
}

void CStreamBuilder::pushBit(const uint8_t bit)
{
	// 1000bits以上の0が連続(m_SyncZeroBitCnt)した後に1が読めたとき、
	// 次のビットからブロックデータが始まると解釈する
	// これを同期をとるという。
	// ただし、0か1かのデコードは前回のデコード状態によって決まる。
	// 初期bitは0として開始しているが、最初に読み出せたビットが0とは限らない.
	// このくい違いは16bit以上の1の連続(m_SyncOneBitCnt)を検出することで判断している。
	// 検出したらフラグを立て、上位処理で前回のデコード状態を反転してもらう。

    // 同期期待ち状態
    if ( m_bSyncLocking ) {
		if( bit == BIT_OFF ){
			++m_SyncZeroBitCnt;
			m_SyncOneBitCnt = 0;
		}
		else {
			++m_SyncOneBitCnt;
			if( 16 <= m_SyncOneBitCnt ){
				m_SyncFlawedPremise = true;
				m_SyncOneBitCnt = 0;
			}
			else if ( (1000) <= m_SyncZeroBitCnt ) {
				m_bSyncLocking = false;
				startSampling();
				DML("The First-GAP bit count: %d\n", m_SyncZeroBitCnt);
			}
			m_SyncZeroBitCnt = 0;
		}
	}
    // データ記録状態
	else {
	    m_BitBuild = (m_BitBuild >> 1) | bit;
        if( ++m_BitCnt == 8 ){
            m_BitCnt = 0;
			if( m_WriteIndex < m_SizeBuff ){
				// 完成した1バイトをバッファに書き込む
				if( m_pBuffer != nullptr ){
					m_pBuffer[m_WriteIndex] = m_BitBuild;
				}
				// CRC32の計算対象範囲内であれば、CRC32を更新する
				if( m_WriteIndex < m_SizeCrc32Target ){
					m_Crc32.UpdateStream(m_BitBuild);
				}
				// 書き込みインデックスを進める
				++m_WriteIndex;
			}
        }
	}
	return;
}


void CStreamBuilder::Start(uint8_t *pBuffer, const uint32_t sizeBuff, const uint32_t sizeCrc32Target)
{
	m_pBuffer = pBuffer;
	m_SizeBuff = sizeBuff;
	m_SizeCrc32Target = sizeCrc32Target;
	m_pBuffer[0] = 0x00;
	m_WriteIndex = 0;
	return;
}

void CStreamBuilder::Restart()
{
	m_bSyncLocking = true;
	m_SyncFlawedPremise = false;
	m_SyncZeroBitCnt = 0;
	m_SyncOneBitCnt = 0;
	m_LastBit = 0;
	m_pBuffer[0] = 0x00;
	m_WriteIndex = 0;
	return;
}

bool CStreamBuilder::IsComplete() const
{
	return (m_SizeBuff <= m_WriteIndex) ? true : false;
}

bool CStreamBuilder::IsSyncLocking() const
{
	return m_bSyncLocking;
}

bool CStreamBuilder::IsSyncFlawedPremise() const
{
	return m_SyncFlawedPremise;
}

void CStreamBuilder::ResetSyncFlawedPremise()
{
	m_SyncFlawedPremise = false;
	return;
}


void CStreamBuilder::PushBitON()
{
	pushBit(BIT_ON);
	m_LastBit = 1;
	return;
}

void CStreamBuilder::PushBitOFF()
{
	pushBit(BIT_OFF);
	m_LastBit = 0;
	return;
}

uint32_t CStreamBuilder::GetBuffSize() const 
{
	return m_SizeBuff;
}

uint32_t CStreamBuilder::GetByteLen() const
{
	return m_WriteIndex;
}

uint8_t *CStreamBuilder::GetPtrBuffer()
{
	return m_pBuffer;
}

uint32_t CStreamBuilder::GetCRC32() const
{
	return m_Crc32.FinishStream();
}

uint8_t CStreamBuilder::GetLastBit() const
{
	return m_LastBit;
}

void CStreamBuilder::InvertLastBit()
{
	m_LastBit = !m_LastBit;
	return;
}


