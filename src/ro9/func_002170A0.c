typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_002170A0(void)
{
    register u32 SP_a0 asm("$4");
    volatile u32 pad[4];
    volatile u32 keep = SP_a0;
    register u32 fp asm("$2");
    u32 SP_rv1;
    __asm__ volatile("lw $4,16($29)
	lw $2,16($29)
	lb $2,2($2)
	"
                     "dsll32 $2,$2,24
	dsra32 $2,$2,24
	"
                     "sll $3,$2,2
	lui $2,0x5B
	addiu $2,$2,8928
	"
                     "addu $2,$2,$3
	lw $2,0($2)
	"
                     "#SQORIG K=32;P=31:0,29:-32;E=31:0,29:32"
                     : "=r"(fp) : : "$4");
    SP_rv1 = ((u32 (*)(u32))fp)(SP_a0);
}

__asm__(".word 0x00000000
	.word 0x27BDFFF0
	.word 0xAFA40000
	.word 0x8FA40000
	.word 0x80830002
	.word 0x24630001
	.word 0xA0830002
	.word 0x3C0300B7
	.word 0xA4608418
	.word 0x24040008
	.word 0x8FA30000
	.word 0xA0640008
	.word 0x8FA30000
	.word 0xA0600009
	.word 0x8FA30000
	.word 0xA060000F
	.word 0x27BD0010
	.word 0x03E00008
	.word 0x00000000
	.word 0x00000000
	.word 0x00000000");
