typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

void func_00584120(void);
void func_00583C20(void);

void func_00583B60(void)
{
    register s32 SP_rv2 asm("$2");
    for (;;) {
        __asm__ volatile("lui $2,0x7000\n\tlw $2,0x110C($2)\n\taddiu $3,$2,-2\n\t"
                         "lui $2,0x7000\n\tsw $3,0x110C($2)\n\t"
                         "lh $2,0($3)\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10\n\t"
                         "andi $3,$2,0xffff\n\tlui $2,0x7000\n\tsw $3,0x1118($2)\n\t"
                         "lui $2,0x7000\n\tlh $2,0x1118($2)\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10" : : : "$3");
        if (SP_rv2 < 0) {
            __asm__ volatile("lui $2,0x7000\n\tlw $3,0x1118($2)\n\t"
                             "lui $2,0xB8\n\taddu $3,$3,$2\n\t"
                             "lui $2,0x7000\n\tsw $3,0x1118($2)" : : : "$2", "$3");
            __asm__ volatile("nop");
        }
        func_00584120();
        __asm__ volatile("lui $2,0x7000\n\tlh $2,0x113C($2)\n\taddiu $3,$2,-1\n\t"
                         "lui $2,0x7000\n\tsh $3,0x113C($2)\n\t"
                         "dsll32 $2,$3,0x10\n\tdsra32 $2,$2,0x10\n\t"
                         "dsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10" : : : "$3");
        if (SP_rv2 < 0) break;
    }
    func_00583C20();
}
