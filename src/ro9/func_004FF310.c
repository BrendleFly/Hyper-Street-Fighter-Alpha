typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_004FF310(void)
{
    __asm__ volatile(".word 0x27BDFFF0
	.word 0xFFBF0000
	.word 0x3C027000
	.word 0x8C421114
	.word 0x24430200
	.word 0x3C027000
	.word 0xAC431118
	.word 0x3C027000
	.word 0x8C421114
	.word 0x84430100
	.word 0x3C027000
	.word 0xA4431124
	.word 0x3C027000
	.word 0x84431124
	.word 0x3C027000
	.word 0xA4431128
	.word 0x3C027000
	.word 0x84421128
	.word 0x0002143C
	.word 0x0002143F
	.word 0x00021840
	.word 0x3C02005C
	.word 0x24426320
	.word 0x00621021
	.word 0x8C420000
	.word 0x0040F809
	.word 0x00000000
	.word 0x3C037000
	.word 0x8C631118
	.word 0x84640022
	.word 0x3C037000
	.word 0x8C631118
	.word 0xA464002A
	.word 0x3C037000
	.word 0x8C631118
	.word 0x84640026
	.word 0x3C037000
	.word 0x8C631118
	.word 0xA464002E
	.word 0xDFBF0000
	.word 0x27BD0010
	.word 0x03E00008
	.word 0x00000000
	.word 0x00000000
	.word 0x03E00008\n\t#RAWTAIL" : : : "memory");
}
