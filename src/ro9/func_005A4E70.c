typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_005A4E70(void)
{
    __asm__ volatile(".word 0x3C037000
	.word 0x8C631114
	.word 0x8063C325
	.word 0x0003263C
	.word 0x0004263F
	.word 0x24030002
	.word 0x14830008
	.word 0x00000000
	.word 0x3C037000
	.word 0x8C641110
	.word 0x8483011A
	.word 0x34630004
	.word 0xA483011A
	.word 0x1000000E
	.word 0x00000000
	.word 0x3C037000
	.word 0x8C631114
	.word 0x8063C325
	.word 0x0003263C
	.word 0x0004263F
	.word 0x24030003
	.word 0x14830006
	.word 0x00000000
	.word 0x3C037000
	.word 0x8C641110
	.word 0x8483011A
	.word 0x34630008
	.word 0xA483011A
	.word 0x03E00008\n\t#RAWTAIL" : : : "memory");
}
