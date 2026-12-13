@echo off
cls
del fdsdriver.lst 
.\AILZ80ASM -i fdsdriver.z80 -f -bin fdsdriver.bin -lst -lm full -ts 4

pause
