#pragma once
enum FDS_BLOCK_CODE : uint8_t
{
	FBC_NONE		= 0x00,
	FBC_DISKINFO	= 0x01,
	FBC_FILEAMOUNT	= 0x02,
	FBC_FILEHEDAER	= 0x03,
	FBC_FILEDATA	= 0x04,
	FBC_TESTDATA	= 0x05,
};

#pragma pack(push, 1)

struct FDS_BLOCK_DISKINFO	// Disk header.
{
	uint8_t		BlockCode;		// FBC_DISKINFO.
	uint8_t		Sign[14];		// "*NINTENDO-HVC*"
	uint8_t		LicenseCode;	
	uint8_t		GameName[3];
	uint8_t		GameType;
	uint8_t		GameVer;
	uint8_t		SideNumber;				// 0 = Side A, 1 = Side B. Single-sided disks use 0
	uint8_t		DiskNumber;				// 0 start.
	uint8_t		DiskType;
	uint8_t		Unknown0[1];
	uint8_t		BootFileNo;
	uint8_t		Unknown1[5];
	uint8_t		ManufacturingDate[3];	// BCD, [0]:year, [1]:month, [2]:day
	uint8_t		CountryCode;
	uint8_t		Unknown2[9];
	uint8_t		DiskWriterDate[3];		// BCD, [0]:year, [1]:month, [2]:day
	uint8_t		Unknown3[2];
	uint16_t	DiskWriterSN;			// Disk Writer serial number
	uint8_t		Unknown4[1];
	uint8_t		DiskRewriteCount;
	uint8_t		ActualDiskSide;			// 0=A, 1=B
	uint8_t		DiskType2;				// 00h = yellow disk, FFh = blue disk, FEh = prototype, sample, or internal-use
	uint8_t		DiskVersion;
	uint16_t	CRC16;
};

struct FDS_BLOCK_FILEAMOUNT		// File amount
{
	uint8_t		BlockCode;		// FBC_FILEAMOUNT.
	uint8_t		FileAmount;
	uint16_t	CRC16;
};

struct FDS_BLOCK_FILEHEADER		// File header
{
	uint8_t		BlockCode;		// FBC_FILEHEDAER.
	uint8_t		FileNo;
	uint8_t		FileID;
	uint8_t		FileName[8];		// Uppercase ASCII
	uint16_t	DestinationAddr;	// 
	uint16_t	FileSize;			// Size of data body.
	uint8_t		FileType;
	uint16_t	CRC16;
};

struct FDS_BLOCK_FILEDATA		// File data
{
	uint8_t		BlockCode;		// FBC_FILEDATA.
	uint8_t		FileData[1];	// Variable-length.
								// CRC16 follows at the end.
};

struct FDS_BLOCK_TESTDATA		// Test data
{
	uint8_t		BlockCode;		// FBC_TESTDATA.
	uint8_t		TestData[1];	// Variable-length.
								// CRC16 follows at the end.
};

struct FDS_BLOCK_GAP
{
	uint32_t	GapBitLength;
};
#pragma pack(pop)
