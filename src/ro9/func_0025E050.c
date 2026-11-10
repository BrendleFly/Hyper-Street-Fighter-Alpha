typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_00581CA0(void);

void func_0025E050(void)
{
    register s32 SP_rv2 asm("$2");
    register s32 SP_at1 asm("$1");
    __asm__ volatile("addiu $3,$0,3\n\tlui $2,0x7000\n\tsw $3,0x1124($2)" : : : "$2", "$3");
    __asm__ volatile("lui $2,0x7000\n\tlw $2,0x1118($2)\n\tlh $2,0x36($2)\n\t"
                     "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10\n\t"
                     "andi $3,$2,0xffff\n\tlui $2,0x7000\n\tsw $3,0x1110($2)\n\t"
                     "lui $2,0x7000\n\tlh $2,0x1110($2)\n\t"
                     "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10" : : : "$3");
    if (SP_rv2 < 0) {
        __asm__ volatile("lui $2,0x7000\n\tlw $3,0x1110($2)\n\t"
                         "lui $2,0xB8\n\taddu $3,$3,$2\n\t"
                         "lui $2,0x7000\n\tsw $3,0x1110($2)" : : : "$2", "$3");
    }
    __asm__ volatile("lui $2,0x7000\n\tlw $2,0x1110($2)\n\taddiu $3,$2,0x28\n\t"
                     "lui $2,0x7000\n\tsw $3,0x1104($2)" : : : "$3");
    for (;;) {
        __asm__ volatile("lui $2,0x7000\n\tlw $2,0x1104($2)\n\tlh $2,0($2)\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10\n\t"
                         "andi $3,$2,0xffff\n\tlui $2,0x7000\n\tsw $3,0x1100($2)\n\t"
                         "lui $2,0x7000\n\tlh $2,0x1100($2)\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10" : : : "$3");
        if (SP_rv2 < 0) {
            __asm__ volatile("lui $2,0x7000\n\tlw $3,0x1100($2)\n\t"
                             "lui $2,0xB8\n\taddu $3,$3,$2\n\t"
                             "lui $2,0x7000\n\tsw $3,0x1100($2)" : : : "$2", "$3");
        }
        __asm__ volatile("lui $2,0x7000\n\tlw $2,0x1100($2)\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10\n\t"
                         "dsll32 $3,$2,0x10\n\tdsra32 $3,$3,0x10" : : : "$3");
        __asm__ volatile("lui $2,0x7000\n\tlw $2,0x1118($2)\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10");
        __asm__ volatile("subu $2,$3,$2\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10\n\t"
                         "dsll32 $3,$2,0x10\n\tdsra32 $3,$3,0x10\n\t"
                         "lui $2,0x7000\n\tsw $3,0x1150($2)\n\t"
                         "lui $2,0x7000\n\tlw $3,0x1150($2)\n\t"
                         "lui $2,0x7000\n\tlw $2,0x1100($2)\n\t"
                         "sltu $1,$2,$3");
        __asm__ volatile("beqz $1, 1f
	"
                         "nop
	"
                         "addiu $3,$0,-1
	lui $2,0x7000
	sw $3,0x1158($2)
	"
                         "b 2f
	"
                         "nop
	"
                         ".word 0x00000000
	"
                         "1: lui $2,0x7000
	sw $0,0x1158($2)
	"
                         "2:" : : : "$2", "$3");
        __asm__ volatile("lui $2,0x7000\n\tlw $2,0x1150($2)");
        if (SP_rv2 == 0) {
            __asm__ volatile("lui $2,0x7000\n\tlw $2,0x1104($2)\n\tsh $0,0($2)" : : : "$2");
            goto exit_lui;
        }
        __asm__ volatile("lui $2,0x7000\n\tlw $2,0x1104($2)\n\taddiu $3,$2,2\n\t"
                         "lui $2,0x7000\n\tsw $3,0x1104($2)\n\t"
                         "lui $2,0x7000\n\tlh $2,0x1124($2)\n\taddiu $3,$2,-1\n\t"
                         "lui $2,0x7000\n\tsh $3,0x1124($2)\n\t"
                         "dsll32 $2,$3,0x10\n\tdsra32 $2,$2,0x10\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10" : : : "$3");
        if (SP_rv2 >= 0) continue;
        break;
    }
    __asm__ volatile("nop");
exit_lui:
    {
        register u32 fp asm("$2");
        u32 SP_rv1;
        __asm__ volatile("lui $2,0x58\n\taddiu $2,$2,0x1CA0" : "=r"(fp));
        SP_rv1 = ((u32 (*)())fp)();
    }
}
