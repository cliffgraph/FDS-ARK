set(BinName "fds-ark")

add_executable(
	${BinName}
	global.cpp
	fds-ark.cpp
	timerobj.cpp
	sdfat.cpp
	tools.cpp
	ff/ff.c
	ff/ffsystem.c
	ff/ffunicode.c
	ff/mmc_pico_spi.c
	tool_bitmap.cpp
	CFds.cpp
	fdsfat.cpp
	CCrc32.cpp
	CStreamBuilder.cpp
)


include_directories(ff)

target_compile_definitions(
	${BinName}
	PRIVATE
#	FDS_DUMPER=1			# DUMPER
#	FOR_DEBUG_PRINT=1		# FDS_DUMPERを定義したら、FOR_DEBUG_PRINTも定義すること。
#	FOR_PRINT_WIDTHS=1
#	FDSARK_01B_EARLIER=1	# 01B 以前の基板用にビルドする
)

target_compile_options(
	${BinName}
	PUBLIC -O2 -Wall)

pico_generate_pio_header(
	${BinName}
	${CMAKE_CURRENT_LIST_DIR}/fds-ark.pio
)

## enable usb output, disable uart output
pico_enable_stdio_usb(${BinName} 1)
pico_enable_stdio_uart(${BinName} 0)

target_link_libraries(
	${BinName}
	PRIVATE
	pico_stdlib
	hardware_pio
	hardware_spi
	pico_multicore
	hardware_flash
	hardware_sync
	hardware_psram
	)

# create map/bin/hex/uf2 file etc.
pico_add_extra_outputs(${BinName})

# add url via pico_set_program_url
#example_auto_set_url(${BinName})

