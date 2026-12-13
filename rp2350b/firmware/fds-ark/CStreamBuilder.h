#pragma once
#include <stdint.h>
#include "CCRc32.h"

class CStreamBuilder
{
public:
	static const uint8_t BIT_ON		= 0x80;
	static const uint8_t BIT_OFF	= 0x00;

private:
	bool		m_bSyncLocking;			// ディスク冒頭のGAP期間中かどうか
	uint8_t		*m_pBuffer;				// バッファへのポインタ
	uint32_t	m_SizeBuff;				// バッファのサイズ
	uint32_t	m_SizeCrc32Target;		// CRC32の対象になるデータサイズ
	//
	uint32_t	m_SyncZeroBitCnt; 		// 0[bit] が何ビット連続したかを数えるカウンタ
	uint32_t	m_SyncOneBitCnt; 		// 1[bit] が何ビット連続したかを数えるカウンタ
	bool		m_SyncFlawedPremise;
	//
	uint32_t	m_WriteIndex;
	uint8_t  	m_LastBit;
	int			m_BitCnt;
	uint8_t		m_BitBuild;
	CCRc32		m_Crc32;

public:
	CStreamBuilder();
	virtual ~CStreamBuilder();

private:
	void startSampling();
	void pushBit(const uint8_t bit);

public:
	void Start(uint8_t *pBuffer, const uint32_t sizeBuff, const uint32_t sizeCrc32Target);
	void Restart();
	bool IsComplete() const;
	bool IsSyncLocking() const;
	bool IsSyncFlawedPremise() const;
	void ResetSyncFlawedPremise();
	void PushBitON();
	void PushBitOFF();
	uint32_t GetBuffSize() const;
	uint32_t GetByteLen() const;
	uint8_t *GetPtrBuffer();
	uint32_t GetCRC32() const;
	uint8_t GetLastBit() const;
	void InvertLastBit();
};




