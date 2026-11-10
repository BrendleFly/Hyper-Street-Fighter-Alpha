typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_002514F0(void)
{
    __asm__ volatile(".word 0x27BDFFF0
	.word 0xFFBF0000
	.word 0x3C030066
	.word 0x24630A10
	.word 0x3C027000
	.word 0xAC431100
	.word 0x3C0200BA
	.word 0x3443C2A0
	.word 0x3C027000
	.word 0xAC431104
	.word 0x24030008
	.word 0x3C027000
	.word 0xAC431140
	.word 0x0C0946FC
	.word 0x00000000
	.word 0x3C037000
	.word 0xAC601158
	.word 0x3C037000
	.word 0x8C631114
	.word 0x806300BB
	.word 0x0003263C
	.word 0x0004263F
	.word 0x3C037000
	.word 0xAC641150
	.word 0x3C037000
	.word 0x8C631150
	.word 0x10600007
	.word 0x00000000
	.word 0x3C03FCCC
	.word 0x3464FFFF
	.word 0x3C0300BB
	.word 0xB864C33A
	.word 0x3C0300BB
	.word 0xA864C33D
	.word 0xDFBF0000
	.word 0x27BD0010
	.word 0x03E00008\n\t#RAWTAIL" : : : "memory");
}
