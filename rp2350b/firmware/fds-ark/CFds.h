#pragma once
#include <stdint.h>
#include <memory.h>
#include "pico/types.h"
#include "CCRc32.h"
#include "CStreamBuilder.h"

struct FDS_READ_CTRL
{
	// PIO(読み込み用）
	PIO				PIO_R;
	uint			adFds;
	uint			smFds;
	pio_sm_config	confFds;
	// Work area
	CStreamBuilder	builder;

	// bool		bSync;
	// uint32_t	syncZeroCnt; // 0x00 が何バイト連続したかを数えるカウンタ
	// uint8_t  	lastBit;
	// uint8_t  	bitBuild;
	// uint8_t  	bitCnt;
	// uint32_t	resultCrc;
	// // 
	// bool		bCrcCheckOnly;
};

struct FDS_WRITE_CTRL
{
	// PIO(書込み用）
	PIO		PIO_WRITE;
	uint 	adFds;
	uint 	smFds;
	// 前の一連の書き込みから引き継いだ「最後のデータビット」
	uint8_t lastDataBit = 0;
};

struct FDS_SIDE_BUFF
{
	static const int	FDS_SIDE_SIZE = 65535;
	uint8_t 			bin[FDS_SIDE_SIZE];
};

enum class FDS_FORMAT_TYPE : uint8_t
{
	NONE		= 0,
	FAT12		= 1,	// FAT12 file system format.
	ZEROFILL	= 2,	// Fill-Zero format.
	NOMAG		= 3,	// No magnetic reversal format.
};

class CFds
{
private:
	// 集計用 パルス幅、パルス間幅の集計
	static const int GAPS_NUM = 300;
	uint32_t		m_cntWidth_H[GAPS_NUM];	// パルス幅
	uint32_t		m_cntWidth_L[GAPS_NUM];	// パルス間幅
	uint32_t		m_cntWidth_H_NoSync[GAPS_NUM];	// 同期前のパルス幅
	uint32_t		m_cntWidth_L_NoSync[GAPS_NUM];	// 同期前のパルス間幅

	FDS_SIDE_BUFF	m_Buff;

	// 読み書き
	FDS_READ_CTRL	m_ctrlRead;
	FDS_WRITE_CTRL	m_ctrlWrite;

	// 256バイト分のMFM変換テーブル
	uint16_t m_tableMfmLast_0[256];
	uint16_t m_tableMfmLast_1[256];

	static const int MIN_VALID_PULSE_WIDTH = 6;

	CCRc32	m_Crc32;

#ifdef FDS_DUMPER
	int m_PIndexPsram;
#endif

public:
	CFds();
	virtual ~CFds();

private:
	void initCntWidth();
	uint16_t encodeCellBit(const uint8_t beforeBit, const int byteIndex);
	void initMfmTables();
private:
	void startMotor();
	void stopMotor();
	void stopMotorImmediately();
	void printBinaryDump(const int length, const uint8_t *pBin) const;
	void printWidths(const uint32_t *pL, const uint32_t *pH, const uint32_t *pLNS, const uint32_t *pHNS) const;

public:
	void ResetDrive();
	void SetupPioForWrite();
	void DesetupPioForWrite();
	uint32_t UpdateCrc32();
	bool CheckCrc32();
	bool CheckCrc32(const uint32_t crc32);
	void ZeroFillFatWorkBuff();
	void InitFatWorkBuff();
	void WriteDiskCard();
	void Write2bytesToPio(const uint8_t byte1, const uint8_t byte2);

private:
	bool decodeMfmPulse(const int cnt, const int cntHigh);
	bool readFds(PIO pio, uint sm, const int readSize);
public:
	void SetupPioForRead();
	void DesetupPioForRead();
	bool ReadDiskCard(uint32_t *pCrc32 = nullptr);
	uint32_t CheckCRC32ReadDiskCard();

public:
	void StopMotor();

public:
	uint8_t *GetBufferPtr();

};

