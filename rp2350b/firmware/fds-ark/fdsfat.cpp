
#include <stdio.h>
#include <memory.h>
#include <stdint.h>
#include "fdsfat.h"

void t_InitFdsArkSign(FDS_ARK_SIGN *pSign)
{
	memset(pSign, 0, sizeof(*pSign));
	memcpy(pSign, "FDS-ARK", 7);
	pSign->Major = 1;
	pSign->Minor = 0;
	return;
}
void t_InitFdsBpb(FDS_BPB *pBpb)
{
	memset(pBpb, 0, sizeof(*pBpb));
	// pBpb->BS_jmpBoot[3];
	// pBpb->BS_OEMName[8];
	pBpb->BPB_BytsPerSec = 512;				// 1セクタのバイト数
	pBpb->BPB_SecPerClus = 1;				// 1クラスタのセクタ数
	pBpb->BPB_RsvdSecCnt = 1;				// 予約セクタ数（BPB自身のサイズ）
	pBpb->BPB_NumFATsFAT = 2;				// FATの数
	pBpb->BPB_RootEntCnt = 16;				// ルートディレクトリの最大エントリ数
	pBpb->BPB_TotSec16	 = FDS_SECTOR_NUM;	// 総セクタ数（小容量用）
	pBpb->BPB_Media		 = 0xf0;			// メディアの種類を示す識別子
	pBpb->BPB_FATSz16	 = 1;				// 1つのFATが占めるセクタ数
	pBpb->BPB_SecPerTrk	 = 1;				// 1トラックあたりのセクタ数
	pBpb->BPB_NumHeads	 = 1;				// 磁気ヘッドの数（面数）
	pBpb->BPB_HiddSec	 = 0;				// 隠しセクタ数
	pBpb->BPB_TotSec32	 = 0;				// 総セクタ数（大容量用、FAT12では0）
	return;
}

void t_InitFAT(FDS_FAT *pFat)
{
	memset( pFat, 0x00, sizeof(*pFat));
	// クラスタ0と1は使用されない（クラスタ0と1を示すインデックス値を有無や終端の富豪として使用したいため）
	// なので、クラスタ0と1が示すエントリ0と1は使用されない。
	// しかし、クラスタ0と1には、下記を書き込んでおくのがルール。
	pFat->bin[0] = 0xf0;	// BPB_Media と同じ値を入れておく
	pFat->bin[1] = 0xff;	// 0xff 固定値とする
	pFat->bin[2] = 0xff;	// 0xff 固定値とする
	return;
}

void t_InitFdsSideStr(FDS_SIDE_STR *pStr)
{
	memset( pStr, 0x00, sizeof(*pStr));
	t_InitFdsArkSign(&pStr->sign);
	t_InitFdsBpb(reinterpret_cast<FDS_BPB*>(pStr->sectors[0].bin));
	t_InitFAT(reinterpret_cast<FDS_FAT*>(pStr->sectors[1].bin));
	t_InitFAT(reinterpret_cast<FDS_FAT*>(pStr->sectors[2].bin));
	return;
}


