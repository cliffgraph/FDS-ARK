#include "CCrc32.h"

CCRc32::CCRc32()
{
	generateTable();
	return;
}

CCRc32::~CCRc32()
{
	return;
}

void CCRc32::generateTable()
{
	for (uint32_t t = 0; t < 256; t++) {
		uint32_t c = t;
		for (int j = 0; j < 8; j++) {
			if (c & 1)
				c = 0xEDB88320 ^ (c >> 1);
			else
				c >>= 1;
		}
		m_Crc32Table[t] = c;
	}
	return;
}

void CCRc32::StartStream()
{
	m_crc = 0xFFFFFFFF;
	return;
}

void CCRc32::UpdateStream(const uint8_t byte)
{
    m_crc = m_Crc32Table[(m_crc ^ byte) & 0xFF] ^ (m_crc >> 8);
	return;
}

void CCRc32::UpdateStream(const uint8_t *pData, size_t len)
{
    while (len--) {
        uint8_t byte = *pData++;
        m_crc = m_Crc32Table[(m_crc ^ byte) & 0xFF] ^ (m_crc >> 8);
    }
	return;
}

uint32_t CCRc32::FinishStream() const
{
    return ~m_crc;
}

uint32_t CCRc32::Batch(const uint8_t *pData, const size_t len)
{
	StartStream();
	UpdateStream(pData, len);
	return FinishStream();
}


