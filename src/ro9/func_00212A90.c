typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_00212A90(void)
{
    __asm__ volatile(".word 0x3C027000
	.word 0x8C431004
	.word 0x3C02001A
	.word 0x8C422790
	.word 0x3401FFFC
	.word 0x00411021
	.word 0x0062102B
	.word 0x14400008
	.word 0x00000000
	.word 0x00000000
	.word 0x00000000
	.word 0x00000000
	.word 0x00000000
	.word 0x00000000
	.word 0x1000FFFA
	.word 0x00000000
	.word 0x3C027000
	.word 0x8C421004
	.word 0x24430004
	.word 0x3C027000
	.word 0xAC431004
	.word 0x3C027000
	.word 0x8C421004
	.word 0x2442FFFC
	.word 0x8C420000
	.word 0x03E00008\n\t#RAWTAIL" : : : "memory");
}
