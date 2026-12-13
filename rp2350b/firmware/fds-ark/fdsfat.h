#pragma once
#pragma pack(push, 1)

const int FDS_SECTOR_DATA_SIZE = 512;
const int FDS_SECTOR_NUM = 104;
const int FDS_TAILS_SECTOR_NUM = 2;

struct FDS_SECTOR
{
	uint8_t		bin[FDS_SECTOR_DATA_SIZE];
//	uint32_t	crc32;
};

struct FDS_ARK_SIGN
{
	uint8_t		Sign[7];
	uint8_t		Major;
	uint8_t		Minor;
	uint8_t		Padding[23];
};

struct FDS_BPB
{
	uint8_t		BS_jmpBoot[3];
	uint8_t		BS_OEMName[8];
	uint16_t	BPB_BytsPerSec;		// 1セクタのバイト数
	uint8_t		BPB_SecPerClus;		// 1クラスタのセクタ数
	uint16_t	BPB_RsvdSecCnt;		// 予約セクタ数（BPB自身のサイズ）
	uint8_t		BPB_NumFATsFAT;		// FATの数
	uint16_t	BPB_RootEntCnt;		// ルートディレクトリの最大エントリ数
	uint16_t	BPB_TotSec16;		// 総セクタ数（小容量用）
	uint8_t		BPB_Media;			// メディアの種類を示す識別子
	uint16_t	BPB_FATSz16;		// 1つのFATが占めるセクタ数
	uint16_t	BPB_SecPerTrk;		// 1トラックあたりのセクタ数
	uint16_t	BPB_NumHeads;		// 磁気ヘッドの数（面数）
	uint32_t	BPB_HiddSec;		// 隠しセクタ数
	uint32_t	BPB_TotSec32;		// 総セクタ数（大容量用、FAT12では0）
};

struct FDS_SIDE_STR
{
	FDS_ARK_SIGN	sign;
	FDS_SECTOR		sectors[FDS_SECTOR_NUM];
		// [0] BPB 	1セクタ
		// [1] FAT1 1セクタ	1.5*104 = 156 領域
		// [2] FAT2	1セクタ
		// [3] ROOT	1セクタ 512/32 = 16ファイルまで！
		// [4] DATA	残りのセクタ
	uint32_t		crc32;
	FDS_SECTOR		tails[FDS_TAILS_SECTOR_NUM];
};

struct FDS_FAT
{
	uint8_t			bin[FDS_SECTOR_DATA_SIZE];
};
#pragma pack(pop)

void t_InitFdsArkSign(FDS_ARK_SIGN *pSign);
void t_InitFdsBpb(FDS_BPB *pBpb);
void t_InitFAT(FDS_FAT *pFat);
void t_InitFdsSideStr(FDS_SIDE_STR *pStr);


