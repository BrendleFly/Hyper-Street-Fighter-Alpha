typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_00214F90(void)
{
    __asm__ volatile(".word 0x27BDFFE0
	.word 0xFFBF0010
	.word 0x7FB00000
	.word 0x3C1000B7
	.word 0x26108430
	.word 0x0000202D
	.word 0x0000282D
	.word 0x0C0861D8
	.word 0x00000000
	.word 0x82020004
	.word 0x00022E3C
	.word 0x00052E3F
	.word 0x24040001
	.word 0x0C0861D8
	.word 0x00000000
	.word 0xDFBF0010
	.word 0x7BB00000
	.word 0x27BD0020
	.word 0x03E00008
	.word 0x00000000
	.word 0x27BDFFF0
	.word 0xAFA40000
	.word 0x8FA30000
	.word 0x80640003
	.word 0x8FA30000
	.word 0xA0640001
	.word 0x8FA30000
	.word 0xA0600002
	.word 0x8FA30000
	.word 0xA0600006
	.word 0x27BD0010
	.word 0x03E00008\n\t#RAWTAIL" : : : "memory");
}
