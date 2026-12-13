#pragma once
#include <stdint.h>

namespace fdsark {

#pragma pack(push,1)

static const uint8_t DEVICENO_FDSCARD = 1;
static const uint8_t DEVICENO_microSD = 2;

enum class IFCMD : uint8_t
{
	NONE					= 0x00,	// none
	INITIALIZE				= 0x01, // 初期化処理の実行を要求する
	READ_SECTOR				= 0x02,	// デバイスからセクタデータを読み出すことを要求する
	WRITE_SECTOR			= 0x03,	// デバイスへセクタデータを書き込むことを要求する
	FORMAT					= 0x04,	// デバイスへフォーマットの実行を要求する
	MOTOR_STOP				= 0x05,	// モーターを停止させることを要求する
	MEDIA_STATUS			= 0x06,	// ディスクの有無、変更状態の返答を要求する
	CHECK_WRITEPROTECT		= 0x07,	// ライトプロテクトがONかチェックする
	GET_DEVICE_PARAMS		= 0x08, // デバイスパラメータを要求する
	PRINT_PARAMS			= 0xF0,	// デバッグ機能：値の引き渡し
};

struct STR_DEVQ_GET_PARAMS
{
	uint8_t		device_type;			// Device type, 0=Block device
	uint16_t	sector_size;
	uint32_t	num_sectors;			// Total number of available sectors.
	uint8_t		flags;					// 
	uint16_t	num_cylinders;			// 0
	uint8_t		num_heads;				// 0
	uint8_t		num_sectors_per_track;	// 0
};

struct STR_INITIALIZE
{
	IFCMD					code;					// IFCMD::INITIALIZE
};

struct STR_READ_SECTOR
{
	IFCMD					code;					// IFCMD::READ_SECTOR
	uint8_t					device_no;				// 対象デバイス番号 0～(将来はFDS-ARKが複数のデバイスをもつ」ことを想定している）
	uint16_t				sector_no;				// 対象セクタ番号 0～
	uint8_t					result_code;			// 読込の成否
	uint8_t					bin[512];				// 読み出したセクタデータが書く脳される
};

struct STR_WRITE_SECTOR
{
	IFCMD					code;					// IFCMD::WRITE_SECTOR
	uint8_t					device_no;				// 対象デバイス番号 0～(将来はFDS-ARKが複数のデバイスをもつ」ことを想定している）
	uint16_t				sector_no;				// 対象セクタ番号 0～
	uint8_t					result_code;			// 書込みの成否
	uint8_t					bin[512];				// 書込みたいセクタデータを格納する
};

struct STR_FORMAT
{
	IFCMD					code;					// IFCMD::FORMAT
	uint8_t					device_no;				// 将来対応：対象デバイス番号 0～(将来はFDS-ARKが複数のデバイスをもつ」ことを想定している）
	uint8_t					format_type;			// 将来対応：フォーマット方法
	uint8_t					result_code;			// 成功、失敗
};

struct STR_MOTOR_STOP
{
	IFCMD					code;					// IFCMD::MOTOR_STOP
	uint8_t					device_no;				// 対象デバイス番号 0～(将来はFDS-ARKが複数のデバイスをもつ」ことを想定している）
	uint8_t					result_code;			// 成功、失敗
};

struct STR_MEDIA_STATUS
{
	IFCMD					code;					// IFCMD::MEDIA_STATUS
	uint8_t					device_no;				// 対象デバイス番号 0～(将来はFDS-ARKが複数のデバイスをもつ」ことを想定している）
	uint8_t					status;					// 0=メディアあり、1=メディア無し、2=メディアはあるが交換されている
	uint8_t					result_code;			// 成功、失敗
};

struct STR_CHECK_WRITEPROTECT
{
	IFCMD					code;					// IFCMD::CHECK_WRITEPROTECT
	uint8_t					device_no;				// 対象デバイス番号 0～(将来はFDS-ARKが複数のデバイスをもつ」ことを想定している）
	uint8_t					status;					// 0=ライトプロテクトOFF、1=ON
};

struct STR_GET_DEVICE_PARAMS
{
	IFCMD					code;					// IFCMD::MEDIA_STATUS
	uint8_t					device_no;				// 対象デバイス番号 0～(将来はFDS-ARKが複数のデバイスをもつ」ことを想定している）
	uint8_t					result_code;			// 成功、失敗
	STR_DEVQ_GET_PARAMS		params;
};

struct STR_PRINT_PARAMS
{
	IFCMD					code;					// IFCMD::PRINT_PARAMS
	uint8_t					value;
};

union CMDS
{
	IFCMD					code;				// （コマンドコードの参照）
	STR_INITIALIZE			initialize;
	STR_READ_SECTOR			read_sector;
	STR_WRITE_SECTOR		write_sector;
	STR_FORMAT				format;
	STR_MOTOR_STOP			motor_stop;
	STR_MEDIA_STATUS		media_status;
	STR_CHECK_WRITEPROTECT	check_writeprotect;
	STR_GET_DEVICE_PARAMS	get_device_params;
	STR_PRINT_PARAMS		print_value;
};

struct PICO_IF
{
	uint8_t	magic_word[12];			// msx -> pico	"OPEN THE ARK"
	// command
	IFCMD	cmd_res;				// msx <- pico
	CMDS	cmds;					// msx -> pico
};

#pragma pack(pop)

}; // namespace fdsark
