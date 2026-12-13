#include "sdfat.h"
#include <stdio.h>
#include <memory.h>
#include "def_gpio.h"

static FATFS g_fs;

void sd_setupSpiSpeed()
{
	spi_init( SPIDEV, 10 * 1000 * 1000 ); 	/* 10Mbps */
	return;
}

bool sd_fatGetParams(uint32_t *pNumSect, uint16_t *pSizeSect)
{
    FRESULT  ret;
    ret = f_mount(&g_fs, "", 1);
    *pNumSect = (uint32_t)g_fs.fsize;
#if FF_MAX_SS == FF_MIN_SS
    *pSizeSect = (uint16_t)(FF_MAX_SS);
#else
    *pSizeSect = (uint16_t)g_fs.ssize;
#endif
    f_mount(nullptr, "", 0);
    return (ret == FR_OK) ? true : false;
}

int sd_fatMakdir(const char *pPath)
{
    FRESULT  ret;
    ret = f_mount(&g_fs, "", 1);
    if( ret != FR_OK ) {
        return 0;
    }
    ret = f_mkdir(pPath);
    if( ret != FR_OK ) {
        f_mount(nullptr,"",0);
        return 0;
    }
    f_mount(nullptr,"",0);
	return 1;
}

int sd_fatWriteFileTo(const char *pFileName, const char *pBuff, int size, bool bAppend )
{
    FRESULT  ret;
    ret = f_mount(&g_fs, "", 1);
    if( ret != FR_OK ) {
        return 0;
    }
    FIL  fil;
	BYTE mode = (bAppend) ? (FA_WRITE|FA_OPEN_APPEND) : (FA_WRITE|FA_CREATE_ALWAYS);
    ret = f_open( &fil, pFileName, mode);
    if( ret != FR_OK ) {
        f_mount(nullptr,"",0);
        return 0;
    }
    UINT  wsize;
    ret = f_write( &fil, pBuff, (UINT)size, &wsize );
    if( ret != FR_OK ) {
        wsize = 0;
    }
    f_close( &fil );
    f_mount(nullptr,"",0);
    return  (int)wsize;
}

bool sd_fatReadFileFrom(const char *pFileName, const int buffSize, uint8_t *pBuff, UINT *pReadSize)
{
    FRESULT  ret;
    ret = f_mount( &g_fs, "", 1 );
    if( ret != FR_OK ) {
        return false;
    }
    FIL  fil;
    ret = f_open( &fil, pFileName, FA_READ|FA_OPEN_EXISTING );
    if( ret != FR_OK ) {
        f_mount(nullptr,"",0);
        return false;
    }
    ret = f_read( &fil, pBuff, (UINT)buffSize, pReadSize);
    if( ret != FR_OK ) {
	    f_close( &fil );
        f_mount(nullptr,"",0);
        return false;
    }
    f_close( &fil );
    f_mount(nullptr,"",0);
    return true;
}

bool sd_fatReadFileFromOffset(
	const char *pFileName, const int offset,
	const int buffSize, uint8_t *pBuff, UINT *pReadSize)
{
	// offset は、ファイル先頭からの相対位置です。
	// この位置からファイルを読みだします。

    FRESULT  ret;
    ret = f_mount( &g_fs, "", 1 );
    if( ret != FR_OK ) {
        return false;
    }
    FIL  fil;
    ret = f_open( &fil, pFileName, FA_READ|FA_OPEN_EXISTING );
    if( ret != FR_OK ) {
        f_mount(nullptr,"",0);
        return false;
    }

    ret = f_lseek( &fil, (FSIZE_t)offset);
    if( ret != FR_OK ) {
        f_mount(nullptr,"",0);
        return false;
    }

    ret = f_read( &fil, pBuff, (UINT)buffSize, pReadSize);
    if( ret != FR_OK ) {
	    f_close( &fil );
        f_mount(nullptr,"",0);
        return false;
    }
    f_close( &fil );
    f_mount(nullptr,"",0);
    return true;
}


bool sd_fatExistFile(const char *pFileName)
{
    FRESULT  ret;
    ret = f_mount( &g_fs, "", 1 );
    if( ret != FR_OK ) {
        return false;
    }
	FILINFO info;
	ret = f_stat(pFileName, &info);
    if( ret != FR_OK ) {
        f_mount(nullptr,"",0);
        return false;
    }
	if (info.fattrib&AM_DIR) {
        f_mount(nullptr,"",0);
        return false;
    }
    f_mount(nullptr,"",0);
	return true;
}

bool sd_fatRemoveFile(const char *pFileName)
{
    FRESULT  ret;
    ret = f_mount( &g_fs, "", 1 );
    if( ret != FR_OK ) {
        return false;
    }
	ret = f_unlink(pFileName);
    f_mount(nullptr,"",0);
	bool bResult = (ret==FR_OK) ? true : false;
	return bResult;
}

uint32_t sd_fatGetFileSize(const char *pFileName)
{
    FRESULT  ret;
    ret = f_mount( &g_fs, "", 1 );
    if( ret != FR_OK ) {
        return 0;
    }
	FILINFO info;
	ret = f_stat(pFileName, &info);
    f_mount(nullptr,"",0);
	const uint32_t sz = (ret==FR_OK) ? info.fsize : 0;
	return sz;
}


bool sd_ReadSector(uint32_t sectorNo, uint8_t *pBuff)
{
    FRESULT  ret;
    ret = f_mount( &g_fs, "", 1 );
    if( ret != FR_OK ) {
        return false;
    }
    DRESULT dret = disk_read(g_fs.pdrv, (BYTE*)pBuff, (LBA_t)sectorNo, 1);
    f_mount(nullptr,"",0);
    return (dret == RES_OK) ? true : false;
}

bool sd_WriteSector(const uint8_t *pBuff, uint32_t sectorNo)
{
    FRESULT  ret;
    ret = f_mount( &g_fs, "", 1 );
    if( ret != FR_OK ) {
        return false;
    }
    DRESULT dret = disk_write(g_fs.pdrv, (const BYTE*)pBuff, (LBA_t)sectorNo, 1);
    f_mount(nullptr,"",0);
    return (dret == RES_OK) ? true : false;
}



