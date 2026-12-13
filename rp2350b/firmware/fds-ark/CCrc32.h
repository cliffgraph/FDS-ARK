#pragma once
#include <stdint.h>
#include <memory.h>
#include "pico/types.h"

class CCRc32
{
private:
	uint32_t m_Crc32Table[256];
	uint32_t m_crc;

public:
	CCRc32();
	virtual ~CCRc32();

private:
	void generateTable();

public:
	void StartStream();
	void UpdateStream(const uint8_t byte);
	void UpdateStream(const uint8_t *data, const size_t len);
	uint32_t FinishStream() const;
	//
	uint32_t Batch(const uint8_t *data, const size_t len);
};


