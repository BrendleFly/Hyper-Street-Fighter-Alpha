typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_005AA3F0(void)
{
    __asm__ volatile(".word 0x27BDFFF0
	.word 0x27BD0010
	.word 0x03E00008
	.word 0x00000000
	.word 0x27BDFFE0
	.word 0x7FB00000
	.word 0xAFA40010
	.word 0x0000802D
	.word 0x1000000F
	.word 0x00000000
	.word 0x8FA30010
	.word 0x3C02001A
	.word 0x8C42E440
	.word 0x00501021
	.word 0x80420039
	.word 0x0002163C
	.word 0x0002163F
	.word 0x14620004
	.word 0x00000000
	.word 0x0200102D
	.word 0x10000007
	.word 0x00000000
	.word 0x26100001
	.word 0x00000000
	.word 0x2A020003
	.word 0x1440FFF0
	.word 0x00000000
	.word 0x2402FFFF
	.word 0x7BB00000
	.word 0x27BD0020
	.word 0x03E00008\n\t#RAWTAIL" : : : "memory");
}
