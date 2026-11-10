typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_00220210(void)
{
    __asm__ volatile(".word 0x27BDFFB0
	.word 0xFFBF0040
	.word 0x7FB30030
	.word 0x7FB20020
	.word 0x7FB10010
	.word 0x7FB00000
	.word 0x3C02001A
	.word 0x8C42E440
	.word 0x80420024
	.word 0x0002163C
	.word 0x0002163F
	.word 0x1040000B
	.word 0x00000000
	.word 0x3C02001A
	.word 0x9442E6A8
	.word 0x3053FFFF
	.word 0x3C02001A
	.word 0x9442E704
	.word 0x3052FFFF
	.word 0x0000882D
	.word 0x0000802D
	.word 0x10000005
	.word 0x00000000
	.word 0x0000982D
	.word 0x0000902D
	.word 0x0000882D
	.word 0x0000802D
	.word 0x3264FFFF
	.word 0x3245FFFF
	.word 0x3226FFFF
	.word 0x3207FFFF
	.word 0x0C084E44
	.word 0x00000000
	.word 0x0C08BD70
	.word 0x00000000
	.word 0xDFBF0040
	.word 0x7BB30030
	.word 0x7BB20020
	.word 0x7BB10010
	.word 0x7BB00000
	.word 0x27BD0050
	.word 0x03E00008
	.word 0x00000000
	.word 0x00000000
	.word 0x03E00008\n\t#RAWTAIL" : : : "memory");
}
