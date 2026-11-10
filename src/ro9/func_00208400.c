typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
#define SP_SW0(off) __asm__ volatile("lui $3,0x7000\n\tsw $0," #off "($3)" : : : "$3")
#define SP_SW0_R2(off) __asm__ volatile("lui $2,0x7000\n\tsw $0," #off "($2)" : : : "$2")
#define SP_SW0_R3(off) __asm__ volatile("lui $3,0x7000\n\tsw $0," #off "($3)" : : : "$3")
#define SP_SW_R2(off, v) __asm__ volatile("lui $2,0x7000\n\tsw %0," #off "($2)" :: "r"(v) : "$2")
#define SP_SW_R3(off, v) __asm__ volatile("lui $3,0x7000\n\tsw %0," #off "($3)" :: "r"(v) : "$3")
#define SP_SB_R2(off, v) __asm__ volatile("lui $2,0x7000\n\tsb %0," #off "($2)" :: "r"(v) : "$2")
#define SP_SB_R3(off, v) __asm__ volatile("lui $3,0x7000\n\tsb %0," #off "($3)" :: "r"(v) : "$3")
#define SP_SH_R2(off, v) __asm__ volatile("lui $2,0x7000\n\tsh %0," #off "($2)" :: "r"(v) : "$2")
#define SP_SH_R3(off, v) __asm__ volatile("lui $3,0x7000\n\tsh %0," #off "($3)" :: "r"(v) : "$3")
#define SP_LW(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #off "($3)" : "=r"(r)); r; })
#define SP_LW0_R2(off) ({ register u32 r asm("$2"); __asm__ volatile("lui $3,0x7000\n\tlw $2," #off "($3)" : "=r"(r)); r; })
#define SP_LW0_R3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #off "($3)" : "=r"(r)); r; })
#define SP_LW_R3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #off "($3)" : "=r"(r)); r; })
#define SP_LW_R2(off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #off "($2)" : "=r"(r)); r; })
#define SP_LB(ch, k) ({ register s8 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tlb $3," #k "($3)" : "=r"(r)); r; })
#define SP_LB0(k) ({ register s8 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlb $3," #k "($3)" : "=r"(r)); r; })
#define SP_LB0_R2(k) ({ register s8 r asm("$2"); __asm__ volatile("lui $3,0x7000\n\tlb $2," #k "($3)" : "=r"(r)); r; })
#define SP_LB0_R3(k) ({ register s8 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlb $3," #k "($3)" : "=r"(r)); r; })
#define SP_LH0(k) ({ register s32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlh $3," #k "($3)" : "=r"(r)); r; })
#define SP_LH0_R2(k) ({ register s32 r asm("$2"); __asm__ volatile("lui $3,0x7000\n\tlh $2," #k "($3)" : "=r"(r)); r; })
#define SP_LH0_R3(k) ({ register s32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlh $3," #k "($3)" : "=r"(r)); r; })
#define SP_LHU0(k) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlhu $3," #k "($3)" : "=r"(r)); r; })
#define SP_LHU0_R2(k) ({ register u32 r asm("$2"); __asm__ volatile("lui $3,0x7000\n\tlhu $2," #k "($3)" : "=r"(r)); r; })
#define SP_LHU0_R3(k) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlhu $3," #k "($3)" : "=r"(r)); r; })
#define SP_LBU0(k) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlbu $3," #k "($3)" : "=r"(r)); r; })
#define SP_LBU0_R2(k) ({ register u32 r asm("$2"); __asm__ volatile("lui $3,0x7000\n\tlbu $2," #k "($3)" : "=r"(r)); r; })
#define SP_LBU0_R3(k) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlbu $3," #k "($3)" : "=r"(r)); r; })
#define SP_LBU(ch, k) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tlbu $3," #k "($3)" : "=r"(r)); r; })
#define SP_LH16(ch, k) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tlhu $3," #k "($3)" : "=r"(r)); r; })
#define SP_LH(ch, k) ({ register s32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tlh $3," #k "($3)" : "=r"(r)); r; })
#define SP_SB0(ch, k) __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tsb $0," #k "($3)" : : : "$3")
#define SP_SB(ch, k, v) __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tsb %0," #k "($3)" :: "r"(v) : "$3")
#define SP_SH(ch, k, v) __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tsh %0," #k "($3)" :: "r"(v) : "$3")
#define SP_SW(off, v) __asm__ volatile("lui $3,0x7000\n\tsw %0," #off "($3)" :: "r"(v) : "$3")
#define SP_SW_W8(off, cval) __asm__ volatile("dsll32 $4,%0,0x18\n\tdsra32 $4,$4,0x18\n\tlui $3,0x7000\n\tsw $4," #off "($3)" :: "r"(cval) : "$3", "$4")
#define SP_SW_W16(off, cval) __asm__ volatile("dsll32 $4,%0,0x10\n\tdsra32 $4,$4,0x10\n\tlui $3,0x7000\n\tsw $4," #off "($3)" :: "r"(cval) : "$3", "$4")
#define SP_SW_W8_R2(off, cval) __asm__ volatile("dsll32 $2,%0,0x18\n\tdsra32 $2,$2,0x18\n\tlui $3,0x7000\n\tsw $2," #off "($3)" :: "r"(cval) : "$3", "$2")
#define SP_SW_W8_R3(off, cval) __asm__ volatile("dsll32 $3,%0,0x18\n\tdsra32 $3,$3,0x18\n\tlui $3,0x7000\n\tsw $3," #off "($3)" :: "r"(cval) : "$3", "$3")
#define SP_SW_W8_R4(off, cval) __asm__ volatile("dsll32 $4,%0,0x18\n\tdsra32 $4,$4,0x18\n\tlui $3,0x7000\n\tsw $4," #off "($3)" :: "r"(cval) : "$3", "$4")
#define SP_SW_W8_R5(off, cval) __asm__ volatile("dsll32 $5,%0,0x18\n\tdsra32 $5,$5,0x18\n\tlui $3,0x7000\n\tsw $5," #off "($3)" :: "r"(cval) : "$3", "$5")
#define SP_SW_W8_R6(off, cval) __asm__ volatile("dsll32 $6,%0,0x18\n\tdsra32 $6,$6,0x18\n\tlui $3,0x7000\n\tsw $6," #off "($3)" :: "r"(cval) : "$3", "$6")
#define SP_SW_W16_R2(off, cval) __asm__ volatile("dsll32 $2,%0,0x10\n\tdsra32 $2,$2,0x10\n\tlui $3,0x7000\n\tsw $2," #off "($3)" :: "r"(cval) : "$3", "$2")
#define SP_SW_W16_R3(off, cval) __asm__ volatile("dsll32 $3,%0,0x10\n\tdsra32 $3,$3,0x10\n\tlui $3,0x7000\n\tsw $3," #off "($3)" :: "r"(cval) : "$3", "$3")
#define SP_SW_W16_R4(off, cval) __asm__ volatile("dsll32 $4,%0,0x10\n\tdsra32 $4,$4,0x10\n\tlui $3,0x7000\n\tsw $4," #off "($3)" :: "r"(cval) : "$3", "$4")
#define SP_SW_W16_R5(off, cval) __asm__ volatile("dsll32 $5,%0,0x10\n\tdsra32 $5,$5,0x10\n\tlui $3,0x7000\n\tsw $5," #off "($3)" :: "r"(cval) : "$3", "$5")
#define SP_SW_W16_R6(off, cval) __asm__ volatile("dsll32 $6,%0,0x10\n\tdsra32 $6,$6,0x10\n\tlui $3,0x7000\n\tsw $6," #off "($3)" :: "r"(cval) : "$3", "$6")
#define SP_SB_D(off, v) __asm__ volatile("lui $3,0x7000
	sb %0," #off "($3)" :: "r"(v) : "$3")
#define SP_SH_D(off, v) __asm__ volatile("lui $3,0x7000
	sh %0," #off "($3)" :: "r"(v) : "$3")
#define SP_SW_D(off, v) __asm__ volatile("lui $3,0x7000
	sw %0," #off "($3)" :: "r"(v) : "$3")
#define SP_LBW(ch, k) ({ register s32 r asm("$3"); __asm__ volatile("lui $3,0x7000
	lw $3," #ch "($3)
	lb $3," #k "($3)
	dsll32 $3,$3,0x18
	dsra32 $3,$3,0x18" : "=r"(r)); r; })
#define SP_LHW(ch, k) ({ register s32 r asm("$3"); __asm__ volatile("lui $3,0x7000
	lw $3," #ch "($3)
	lh $3," #k "($3)
	dsll32 $3,$3,0x10
	dsra32 $3,$3,0x10" : "=r"(r)); r; })
#define SP_W8TO(out, v) __asm__ volatile("dsll32 %0,%1,0x18\n\tdsra32 %0,%0,0x18" : "=r"(out) : "r"(v))
#define SP_W16TO(out, v) __asm__ volatile("dsll32 %0,%1,0x10\n\tdsra32 %0,%0,0x10" : "=r"(out) : "r"(v))
#define SP_ANDI(v, m) ({ register u32 r; __asm__ volatile("andi %0,%1," #m : "=r"(r) : "r"(v)); r; })
#define SP_ORI(v, m) ({ register u32 r; __asm__ volatile("ori %0,%1," #m : "=r"(r) : "r"(v)); r; })
#define SP_XORI(v, m) ({ register u32 r; __asm__ volatile("xori %0,%1," #m : "=r"(r) : "r"(v)); r; })
#define SP_ADDIU(v, m) ({ register u32 r; __asm__ volatile("addiu %0,%1," #m : "=r"(r) : "r"(v)); r; })
#define SP_SLL(v, s) ({ register u32 r; __asm__ volatile("sll %0,%1," #s : "=r"(r) : "r"(v)); r; })
#define SP_SRA(v, s) ({ register u32 r; __asm__ volatile("sra %0,%1," #s : "=r"(r) : "r"(v)); r; })
#define SP_SRL(v, s) ({ register u32 r; __asm__ volatile("srl %0,%1," #s : "=r"(r) : "r"(v)); r; })
#define SP_ADDR(h, l) ({ register u32 r; __asm__ volatile("lui %0," #h "\n\taddiu %0,%0," #l : "=r"(r)); r; })
#define SP_SW_ABS_R2(hi, lo, v) __asm__ volatile("lui $2," #hi "\n\tsw %0," #lo "($2)" :: "r"(v) : "$2")
#define SP_SW_ABS_R3(hi, lo, v) __asm__ volatile("lui $3," #hi "\n\tsw %0," #lo "($3)" :: "r"(v) : "$3")
#define SP_SW_ABS_R4(hi, lo, v) __asm__ volatile("lui $4," #hi "\n\tsw %0," #lo "($4)" :: "r"(v) : "$4")
#define SP_SW_ABS_R5(hi, lo, v) __asm__ volatile("lui $5," #hi "\n\tsw %0," #lo "($5)" :: "r"(v) : "$5")
#define SP_SW_ABS_R6(hi, lo, v) __asm__ volatile("lui $6," #hi "\n\tsw %0," #lo "($6)" :: "r"(v) : "$6")
#define SP_SB_ABS_R2(hi, lo, v) __asm__ volatile("lui $2," #hi "\n\tsb %0," #lo "($2)" :: "r"(v) : "$2")
#define SP_SB_ABS_R3(hi, lo, v) __asm__ volatile("lui $3," #hi "\n\tsb %0," #lo "($3)" :: "r"(v) : "$3")
#define SP_SB_ABS_R4(hi, lo, v) __asm__ volatile("lui $4," #hi "\n\tsb %0," #lo "($4)" :: "r"(v) : "$4")
#define SP_SB_ABS_R5(hi, lo, v) __asm__ volatile("lui $5," #hi "\n\tsb %0," #lo "($5)" :: "r"(v) : "$5")
#define SP_SB_ABS_R6(hi, lo, v) __asm__ volatile("lui $6," #hi "\n\tsb %0," #lo "($6)" :: "r"(v) : "$6")
#define SP_SH_ABS_R2(hi, lo, v) __asm__ volatile("lui $2," #hi "\n\tsh %0," #lo "($2)" :: "r"(v) : "$2")
#define SP_SH_ABS_R3(hi, lo, v) __asm__ volatile("lui $3," #hi "\n\tsh %0," #lo "($3)" :: "r"(v) : "$3")
#define SP_SH_ABS_R4(hi, lo, v) __asm__ volatile("lui $4," #hi "\n\tsh %0," #lo "($4)" :: "r"(v) : "$4")
#define SP_SH_ABS_R5(hi, lo, v) __asm__ volatile("lui $5," #hi "\n\tsh %0," #lo "($5)" :: "r"(v) : "$5")
#define SP_SH_ABS_R6(hi, lo, v) __asm__ volatile("lui $6," #hi "\n\tsh %0," #lo "($6)" :: "r"(v) : "$6")
#define SP_SW0_ABS_R2(hi, lo) __asm__ volatile("lui $2," #hi "\n\tsw $0," #lo "($2)" :: : "$2")
#define SP_SW0_ABS_R3(hi, lo) __asm__ volatile("lui $3," #hi "\n\tsw $0," #lo "($3)" :: : "$3")
#define SP_SW0_ABS_R4(hi, lo) __asm__ volatile("lui $4," #hi "\n\tsw $0," #lo "($4)" :: : "$4")
#define SP_SW0_ABS_R5(hi, lo) __asm__ volatile("lui $5," #hi "\n\tsw $0," #lo "($5)" :: : "$5")
#define SP_SW0_ABS_R6(hi, lo) __asm__ volatile("lui $6," #hi "\n\tsw $0," #lo "($6)" :: : "$6")
#define SP_SW_W8_ABS_R2(hi, lo, cval) __asm__ volatile("dsll32 $2,%0,0x18\n\tdsra32 $2,$2,0x18\n\tlui $2," #hi "\n\tsw $2," #lo "($2)" :: "r"(cval) : "$2")
#define SP_SW_W8_ABS_R3(hi, lo, cval) __asm__ volatile("dsll32 $3,%0,0x18\n\tdsra32 $3,$3,0x18\n\tlui $3," #hi "\n\tsw $3," #lo "($3)" :: "r"(cval) : "$3")
#define SP_SW_W8_ABS_R4(hi, lo, cval) __asm__ volatile("dsll32 $4,%0,0x18\n\tdsra32 $4,$4,0x18\n\tlui $4," #hi "\n\tsw $4," #lo "($4)" :: "r"(cval) : "$4")
#define SP_SW_W8_ABS_R5(hi, lo, cval) __asm__ volatile("dsll32 $5,%0,0x18\n\tdsra32 $5,$5,0x18\n\tlui $5," #hi "\n\tsw $5," #lo "($5)" :: "r"(cval) : "$5")
#define SP_SW_W8_ABS_R6(hi, lo, cval) __asm__ volatile("dsll32 $6,%0,0x18\n\tdsra32 $6,$6,0x18\n\tlui $6," #hi "\n\tsw $6," #lo "($6)" :: "r"(cval) : "$6")
#define SP_SW_W16_ABS_R2(hi, lo, cval) __asm__ volatile("dsll32 $2,%0,0x10\n\tdsra32 $2,$2,0x10\n\tlui $2," #hi "\n\tsw $2," #lo "($2)" :: "r"(cval) : "$2")
#define SP_SW_W16_ABS_R3(hi, lo, cval) __asm__ volatile("dsll32 $3,%0,0x10\n\tdsra32 $3,$3,0x10\n\tlui $3," #hi "\n\tsw $3," #lo "($3)" :: "r"(cval) : "$3")
#define SP_SW_W16_ABS_R4(hi, lo, cval) __asm__ volatile("dsll32 $4,%0,0x10\n\tdsra32 $4,$4,0x10\n\tlui $4," #hi "\n\tsw $4," #lo "($4)" :: "r"(cval) : "$4")
#define SP_SW_W16_ABS_R5(hi, lo, cval) __asm__ volatile("dsll32 $5,%0,0x10\n\tdsra32 $5,$5,0x10\n\tlui $5," #hi "\n\tsw $5," #lo "($5)" :: "r"(cval) : "$5")
#define SP_SW_W16_ABS_R6(hi, lo, cval) __asm__ volatile("dsll32 $6,%0,0x10\n\tdsra32 $6,$6,0x10\n\tlui $6," #hi "\n\tsw $6," #lo "($6)" :: "r"(cval) : "$6")
#define SP_LW_GP_R2(hi, lo, off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlw $2," #off "($2)" : "=r"(r)); r; })
#define SP_LW_GP_R3(hi, lo, off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlw $3," #off "($3)" : "=r"(r)); r; })
#define SP_LW_GP_R4(hi, lo, off) ({ register u32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlw $4," #off "($4)" : "=r"(r)); r; })
#define SP_LW_GP_R5(hi, lo, off) ({ register u32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlw $5," #off "($5)" : "=r"(r)); r; })
#define SP_LW_GP_R6(hi, lo, off) ({ register u32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlw $6," #off "($6)" : "=r"(r)); r; })
#define SP_LB_GP_R2(hi, lo, off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlb $2," #off "($2)" : "=r"(r)); r; })
#define SP_LB_GP_R3(hi, lo, off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlb $3," #off "($3)" : "=r"(r)); r; })
#define SP_LB_GP_R4(hi, lo, off) ({ register s32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlb $4," #off "($4)" : "=r"(r)); r; })
#define SP_LB_GP_R5(hi, lo, off) ({ register s32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlb $5," #off "($5)" : "=r"(r)); r; })
#define SP_LB_GP_R6(hi, lo, off) ({ register s32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlb $6," #off "($6)" : "=r"(r)); r; })
#define SP_LBU_GP_R2(hi, lo, off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlbu $2," #off "($2)" : "=r"(r)); r; })
#define SP_LBU_GP_R3(hi, lo, off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlbu $3," #off "($3)" : "=r"(r)); r; })
#define SP_LBU_GP_R4(hi, lo, off) ({ register u32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlbu $4," #off "($4)" : "=r"(r)); r; })
#define SP_LBU_GP_R5(hi, lo, off) ({ register u32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlbu $5," #off "($5)" : "=r"(r)); r; })
#define SP_LBU_GP_R6(hi, lo, off) ({ register u32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlbu $6," #off "($6)" : "=r"(r)); r; })
#define SP_LH_GP_R2(hi, lo, off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlh $2," #off "($2)" : "=r"(r)); r; })
#define SP_LH_GP_R3(hi, lo, off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlh $3," #off "($3)" : "=r"(r)); r; })
#define SP_LH_GP_R4(hi, lo, off) ({ register s32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlh $4," #off "($4)" : "=r"(r)); r; })
#define SP_LH_GP_R5(hi, lo, off) ({ register s32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlh $5," #off "($5)" : "=r"(r)); r; })
#define SP_LH_GP_R6(hi, lo, off) ({ register s32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlh $6," #off "($6)" : "=r"(r)); r; })
#define SP_LHU_GP_R2(hi, lo, off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlhu $2," #off "($2)" : "=r"(r)); r; })
#define SP_LHU_GP_R3(hi, lo, off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlhu $3," #off "($3)" : "=r"(r)); r; })
#define SP_LHU_GP_R4(hi, lo, off) ({ register u32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlhu $4," #off "($4)" : "=r"(r)); r; })
#define SP_LHU_GP_R5(hi, lo, off) ({ register u32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlhu $5," #off "($5)" : "=r"(r)); r; })
#define SP_LHU_GP_R6(hi, lo, off) ({ register u32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlhu $6," #off "($6)" : "=r"(r)); r; })
#define SP_LBW_GP_R2(hi, lo, off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlb $2," #off "($2)\n\tdsll32 $2,$2,0x18\n\tdsra32 $2,$2,0x18" : "=r"(r)); r; })
#define SP_LBW_GP_R3(hi, lo, off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlb $3," #off "($3)\n\tdsll32 $3,$3,0x18\n\tdsra32 $3,$3,0x18" : "=r"(r)); r; })
#define SP_LBW_GP_R4(hi, lo, off) ({ register s32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlb $4," #off "($4)\n\tdsll32 $4,$4,0x18\n\tdsra32 $4,$4,0x18" : "=r"(r)); r; })
#define SP_LBW_GP_R5(hi, lo, off) ({ register s32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlb $5," #off "($5)\n\tdsll32 $5,$5,0x18\n\tdsra32 $5,$5,0x18" : "=r"(r)); r; })
#define SP_LBW_GP_R6(hi, lo, off) ({ register s32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlb $6," #off "($6)\n\tdsll32 $6,$6,0x18\n\tdsra32 $6,$6,0x18" : "=r"(r)); r; })
#define SP_LHW_GP_R2(hi, lo, off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2," #hi "\n\tlw $2," #lo "($2)\n\tlh $2," #off "($2)\n\tdsll32 $2,$2,0x10\n\tdsra32 $2,$2,0x10" : "=r"(r)); r; })
#define SP_LHW_GP_R3(hi, lo, off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3," #hi "\n\tlw $3," #lo "($3)\n\tlh $3," #off "($3)\n\tdsll32 $3,$3,0x10\n\tdsra32 $3,$3,0x10" : "=r"(r)); r; })
#define SP_LHW_GP_R4(hi, lo, off) ({ register s32 r asm("$4"); __asm__ volatile("lui $4," #hi "\n\tlw $4," #lo "($4)\n\tlh $4," #off "($4)\n\tdsll32 $4,$4,0x10\n\tdsra32 $4,$4,0x10" : "=r"(r)); r; })
#define SP_LHW_GP_R5(hi, lo, off) ({ register s32 r asm("$5"); __asm__ volatile("lui $5," #hi "\n\tlw $5," #lo "($5)\n\tlh $5," #off "($5)\n\tdsll32 $5,$5,0x10\n\tdsra32 $5,$5,0x10" : "=r"(r)); r; })
#define SP_LHW_GP_R6(hi, lo, off) ({ register s32 r asm("$6"); __asm__ volatile("lui $6," #hi "\n\tlw $6," #lo "($6)\n\tlh $6," #off "($6)\n\tdsll32 $6,$6,0x10\n\tdsra32 $6,$6,0x10" : "=r"(r)); r; })
#define SP_SW0_R3(off) __asm__ volatile("lui $3,0x7000\n\tsw $0," #off "($3)" : : : "$3")
#define SP_SB0_R3(off) __asm__ volatile("lui $3,0x7000\n\tsb $0," #off "($3)" : : : "$3")
#define SP_LHU_B3D3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlhu $3," #off "($3)" : "=r"(r)); r; })
#define SP_ANDII_T4(a, i) ({ register u32 r asm("$4"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_LW_B3D4(off) ({ register u32 r asm("$4"); __asm__ volatile("lui $3,0x7000\n\tlw $4," #off "($3)" : "=r"(r)); r; })
#define SP_ANDII_T5(a, i) ({ register u32 r asm("$5"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_LW_B3D3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #off "($3)" : "=r"(r)); r; })
#define SP_ADDU2_T4(a, b) ({ register u32 r asm("$4"); __asm__ volatile("addu %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_ANDII_T3(a, i) ({ register u32 r asm("$3"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_SLT2_T1(a, b) ({ register u32 r asm("$1"); __asm__ volatile("slt %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_LI_T4(i) ({ register u32 r asm("$4"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_ANDII_T30(a, i) ({ register u32 r asm("$30"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T23(a, i) ({ register u32 r asm("$23"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T22(a, i) ({ register u32 r asm("$22"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T21(a, i) ({ register u32 r asm("$21"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T20(a, i) ({ register u32 r asm("$20"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T19(a, i) ({ register u32 r asm("$19"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T18(a, i) ({ register u32 r asm("$18"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T17(a, i) ({ register u32 r asm("$17"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T16(a, i) ({ register u32 r asm("$16"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })

void func_00208400(void)
{
    register u32 SP_a0 asm("$4");
    register u32 SP_a1 asm("$5");
    register u32 SP_r3 asm("$3");
    register u32 SP_r1 asm("$1");
    register u32 SP_r30 asm("$30");
    register u32 SP_r23 asm("$23");
    register u32 SP_r22 asm("$22");
    register u32 SP_r21 asm("$21");
    register u32 SP_r20 asm("$20");
    register u32 SP_r19 asm("$19");
    register u32 SP_r18 asm("$18");
    register u32 SP_r17 asm("$17");
    register u32 SP_r16 asm("$16");
    volatile u32 w0;
    volatile u32 w1;
    volatile u32 w2;
    volatile u32 w3;
    __asm__ volatile("#SQORIG K=160;P=30:128,23:112,22:96,21:80,20:64,19:48,18:32,17:16,16:0;E=30:128,23:112,22:96,21:80,20:64,19:48,18:32,17:16,16:0");
    SP_SB0_R3(0x1014);
    SP_SB0_R3(0x100D);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LHU_B3D3(0x100C)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
    SP_SW_R3(0x100C, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_ANDII_T5(SP_a0, 65535)));
    __asm__ volatile("sh %0,0x9E($sp)" :: "r"(SP_a1) : "memory");
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
    SP_SW_R3(0x1014, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    SP_W16TO(SP_r3, SP_a0);
    SP_W16TO(SP_a0, SP_r3);
    SP_SW_R3(0x1034, SP_a0);
    __asm__ volatile("lhu %0,0x9E($sp)" : "=r"(SP_r3) :: "memory");
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
    if (SP_r1) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
        SP_SW_R3(0x1038, SP_a0);
        __asm__ volatile("" : : : "memory");
        goto SP_fe1;
    } else {
        SP_SW0_R3(0x1038);
    }
    SP_fe1: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1038)));
    if ((s32)(SP_r3) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("sh %0,0x9C($sp)" :: "r"(SP_r3) : "memory");
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x100C)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
        SP_SW_R3(0x1014, SP_a0);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        SP_W16TO(SP_r3, SP_r3);
        SP_W16TO(SP_a0, SP_r3);
        SP_SW_R3(0x1034, SP_a0);
        __asm__ volatile("lhu %0,0x9C($sp)" : "=r"(SP_r3) :: "memory");
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
        if (SP_r1) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
            SP_SW_R3(0x1038, SP_a0);
            __asm__ volatile("" : : : "memory");
            goto SP_fe2;
        } else {
            SP_SW0_R3(0x1038);
        }
    }
    SP_fe2: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("sh %0,0x9A($sp)" :: "r"(SP_r3) : "memory");
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
    SP_SW_R3(0x1014, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    SP_W16TO(SP_r3, SP_r3);
    SP_W16TO(SP_a0, SP_r3);
    SP_SW_R3(0x1034, SP_a0);
    __asm__ volatile("lhu %0,0x9A($sp)" : "=r"(SP_r3) :: "memory");
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
    if (SP_r1) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
        SP_SW_R3(0x1038, SP_a0);
        __asm__ volatile("" : : : "memory");
        goto SP_fe3;
    } else {
        SP_SW0_R3(0x1038);
    }
    SP_fe3: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1038)));
    if ((s32)(SP_r3) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("sh %0,0x98($sp)" :: "r"(SP_r3) : "memory");
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x100C)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
        SP_SW_R3(0x1014, SP_a0);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        SP_W16TO(SP_r3, SP_r3);
        SP_W16TO(SP_a0, SP_r3);
        SP_SW_R3(0x1034, SP_a0);
        __asm__ volatile("lhu %0,0x98($sp)" : "=r"(SP_r3) :: "memory");
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
        if (SP_r1) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
            SP_SW_R3(0x1038, SP_a0);
            __asm__ volatile("" : : : "memory");
            goto SP_fe4;
        } else {
            SP_SW0_R3(0x1038);
        }
    }
    SP_fe4: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("sh %0,0x96($sp)" :: "r"(SP_r3) : "memory");
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
    SP_SW_R3(0x1014, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    SP_W16TO(SP_r3, SP_r3);
    SP_W16TO(SP_a0, SP_r3);
    SP_SW_R3(0x1034, SP_a0);
    __asm__ volatile("lhu %0,0x96($sp)" : "=r"(SP_r3) :: "memory");
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
    if (SP_r1) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
        SP_SW_R3(0x1038, SP_a0);
        __asm__ volatile("" : : : "memory");
        goto SP_fe5;
    } else {
        SP_SW0_R3(0x1038);
    }
    SP_fe5: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1038)));
    if ((s32)(SP_r3) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("sh %0,0x94($sp)" :: "r"(SP_r3) : "memory");
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x100C)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
        SP_SW_R3(0x1014, SP_a0);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        SP_W16TO(SP_r3, SP_r3);
        SP_W16TO(SP_a0, SP_r3);
        SP_SW_R3(0x1034, SP_a0);
        __asm__ volatile("lhu %0,0x94($sp)" : "=r"(SP_r3) :: "memory");
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
        if (SP_r1) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
            SP_SW_R3(0x1038, SP_a0);
            __asm__ volatile("" : : : "memory");
            goto SP_fe6;
        } else {
            SP_SW0_R3(0x1038);
        }
    }
    SP_fe6: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("sh %0,0x92($sp)" :: "r"(SP_r3) : "memory");
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
    SP_SW_R3(0x1014, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    SP_W16TO(SP_r3, SP_r3);
    SP_W16TO(SP_a0, SP_r3);
    SP_SW_R3(0x1034, SP_a0);
    __asm__ volatile("lhu %0,0x92($sp)" : "=r"(SP_r3) :: "memory");
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
    if (SP_r1) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
        SP_SW_R3(0x1038, SP_a0);
        __asm__ volatile("" : : : "memory");
        goto SP_fe7;
    } else {
        SP_SW0_R3(0x1038);
    }
    SP_fe7: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1038)));
    if ((s32)(SP_r3) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r30) : "0"(SP_ANDII_T30(SP_r3, 0xFFFF)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x100C)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
        SP_SW_R3(0x1014, SP_a0);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        SP_W16TO(SP_r3, SP_r3);
        SP_W16TO(SP_a0, SP_r3);
        SP_SW_R3(0x1034, SP_a0);
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r30, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
        if (SP_r1) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
            SP_SW_R3(0x1038, SP_a0);
            __asm__ volatile("" : : : "memory");
            goto SP_fe8;
        } else {
            SP_SW0_R3(0x1038);
        }
    }
    SP_fe8: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r23) : "0"(SP_ANDII_T23(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
    SP_SW_R3(0x1014, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    SP_W16TO(SP_r3, SP_r3);
    SP_W16TO(SP_a0, SP_r3);
    SP_SW_R3(0x1034, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r23, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
    if (SP_r1) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
        SP_SW_R3(0x1038, SP_a0);
        __asm__ volatile("" : : : "memory");
        goto SP_fe9;
    } else {
        SP_SW0_R3(0x1038);
    }
    SP_fe9: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1038)));
    if ((s32)(SP_r3) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r22) : "0"(SP_ANDII_T22(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x100C)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
        SP_SW_R3(0x1014, SP_a0);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        SP_W16TO(SP_r3, SP_r3);
        SP_W16TO(SP_a0, SP_r3);
        SP_SW_R3(0x1034, SP_a0);
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r22, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
        if (SP_r1) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
            SP_SW_R3(0x1038, SP_a0);
            __asm__ volatile("" : : : "memory");
            goto SP_fe10;
        } else {
            SP_SW0_R3(0x1038);
        }
    }
    SP_fe10: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r21) : "0"(SP_ANDII_T21(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
    SP_SW_R3(0x1014, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    SP_W16TO(SP_r3, SP_r3);
    SP_W16TO(SP_a0, SP_r3);
    SP_SW_R3(0x1034, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r21, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
    if (SP_r1) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
        SP_SW_R3(0x1038, SP_a0);
        __asm__ volatile("" : : : "memory");
        goto SP_fe11;
    } else {
        SP_SW0_R3(0x1038);
    }
    SP_fe11: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1038)));
    if ((s32)(SP_r3) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r20) : "0"(SP_ANDII_T20(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x100C)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
        SP_SW_R3(0x1014, SP_a0);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        SP_W16TO(SP_r3, SP_r3);
        SP_W16TO(SP_a0, SP_r3);
        SP_SW_R3(0x1034, SP_a0);
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r20, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
        if (SP_r1) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
            SP_SW_R3(0x1038, SP_a0);
            __asm__ volatile("" : : : "memory");
            goto SP_fe12;
        } else {
            SP_SW0_R3(0x1038);
        }
    }
    SP_fe12: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r19) : "0"(SP_ANDII_T19(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
    SP_SW_R3(0x1014, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    SP_W16TO(SP_r3, SP_r3);
    SP_W16TO(SP_a0, SP_r3);
    SP_SW_R3(0x1034, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r19, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
    if (SP_r1) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
        SP_SW_R3(0x1038, SP_a0);
        __asm__ volatile("" : : : "memory");
        goto SP_fe13;
    } else {
        SP_SW0_R3(0x1038);
    }
    SP_fe13: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1038)));
    if ((s32)(SP_r3) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r18) : "0"(SP_ANDII_T18(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x100C)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
        SP_SW_R3(0x1014, SP_a0);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        SP_W16TO(SP_r3, SP_r3);
        SP_W16TO(SP_a0, SP_r3);
        SP_SW_R3(0x1034, SP_a0);
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r18, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
        if (SP_r1) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
            SP_SW_R3(0x1038, SP_a0);
            __asm__ volatile("" : : : "memory");
            goto SP_fe14;
        } else {
            SP_SW0_R3(0x1038);
        }
    }
    SP_fe14: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r17) : "0"(SP_ANDII_T17(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
    SP_SW_R3(0x1014, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
    SP_W16TO(SP_r3, SP_r3);
    SP_W16TO(SP_a0, SP_r3);
    SP_SW_R3(0x1034, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r17, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1034)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
    __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_r3, SP_a0)));
    if (SP_r1) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
        SP_SW_R3(0x1038, SP_a0);
        __asm__ volatile("" : : : "memory");
        goto SP_fe15;
    } else {
        SP_SW0_R3(0x1038);
    }
    SP_fe15: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1038)));
    if ((s32)(SP_r3) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r16) : "0"(SP_ANDII_T16(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1014)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x100C)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
        SP_SW_R3(0x1014, SP_a0);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1014)));
        SP_W16TO(SP_a0, SP_r3);
        SP_W16TO(SP_a0, SP_a0);
        SP_SW_R3(0x1034, SP_a0);
        __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_ANDII_T5(SP_r16, 65535)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1034)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_a0, 65535)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
        __asm__ volatile("" : "=r"(SP_r1) : "0"(SP_SLT2_T1(SP_a0, SP_a1)));
        if (SP_r1) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
            SP_SW_R3(0x1038, SP_a0);
            __asm__ volatile("" : : : "memory");
            goto SP_fe16;
        } else {
            SP_SW0_R3(0x1038);
            SP_fe16: ;
        }
    }
}
