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
#define SP_SW0_R2(off) __asm__ volatile("lui $2,0x7000\n\tsw $0," #off "($2)" : : : "$2")
#define SP_LI_T2(i) ({ register u32 r asm("$2"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_LHW0_B2D3W2(off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlh $3," #off "($2)\n\tdsll32 $2,$3,0x10\n\tdsra32 $2,$2,0x10" : "=r"(r) : : "$2","$3"); r; })
#define SP_SUBU2_T2(a, b) ({ register u32 r asm("$2"); __asm__ volatile("subu %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_ANDII_T2(a, i) ({ register u32 r asm("$2"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_NOT2_T3(a) ({ register u32 r asm("$3"); __asm__ volatile("nor %0,%1,$0" : "=r"(r) : "r"(a)); r; })
#define SP_AND2_T4(a, b) ({ register u32 r asm("$4"); __asm__ volatile("and %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_AND2_T2(a, b) ({ register u32 r asm("$2"); __asm__ volatile("and %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_OR2_T4(a, b) ({ register u32 r asm("$4"); __asm__ volatile("or %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_OR2_T3(a, b) ({ register u32 r asm("$3"); __asm__ volatile("or %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_NOT2_T4(a) ({ register u32 r asm("$4"); __asm__ volatile("nor %0,%1,$0" : "=r"(r) : "r"(a)); r; })
#define SP_NOT2_T5(a) ({ register u32 r asm("$5"); __asm__ volatile("nor %0,%1,$0" : "=r"(r) : "r"(a)); r; })
#define SP_AND2_T3(a, b) ({ register u32 r asm("$3"); __asm__ volatile("and %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_OR2_T2(a, b) ({ register u32 r asm("$2"); __asm__ volatile("or %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_LI_T4(i) ({ register u32 r asm("$4"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_LW_B2D4(off) ({ register u32 r asm("$4"); __asm__ volatile("lui $2,0x7000\n\tlw $4," #off "($2)" : "=r"(r)); r; })
#define SP_NEGU_T3(a) ({ register u32 r asm("$3"); __asm__ volatile("subu %0,$0,%1" : "=r"(r) : "r"(a)); r; })
#define SP_LW_B2D2(off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #off "($2)" : "=r"(r)); r; })
#define SP_LI_T3(i) ({ register u32 r asm("$3"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_LHW0_B2D2W2(off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlh %0," #off "($2)\n\tdsll32 %0,%0,0x10\n\tdsra32 %0,%0,0x10" : "=r"(r) : : "$2"); r; })
#define SP_ANDII_T3(a, i) ({ register u32 r asm("$3"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_NOT2_T2(a) ({ register u32 r asm("$2"); __asm__ volatile("nor %0,%1,$0" : "=r"(r) : "r"(a)); r; })
#define SP_AND2_T5(a, b) ({ register u32 r asm("$5"); __asm__ volatile("and %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_OR2_T30(a, b) ({ register u32 r asm("$30"); __asm__ volatile("or %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_OR2_T22(a, b) ({ register u32 r asm("$22"); __asm__ volatile("or %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_AND2_T6(a, b) ({ register u32 r asm("$6"); __asm__ volatile("and %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_LW_B2D3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $2,0x7000\n\tlw $3," #off "($2)" : "=r"(r)); r; })
#define SP_LI_T21(i) ({ register u32 r asm("$21"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_LHW0_B2D2W20(off) ({ register s32 r asm("$20"); __asm__ volatile("lui $2,0x7000\n\tlh $2," #off "($2)\n\tdsll32 $20,$2,0x10\n\tdsra32 $20,$20,0x10" : "=r"(r) : : "$2","$2"); r; })
#define SP_ANDII_T4(a, i) ({ register u32 r asm("$4"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_OR2_T5(a, b) ({ register u32 r asm("$5"); __asm__ volatile("or %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_AND2_T18(a, b) ({ register u32 r asm("$18"); __asm__ volatile("and %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_AND2_T17(a, b) ({ register u32 r asm("$17"); __asm__ volatile("and %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_ANDII_T16(a, i) ({ register u32 r asm("$16"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_LHW0_B2D4W2(off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlh $4," #off "($2)\n\tdsll32 $2,$4,0x10\n\tdsra32 $2,$2,0x10" : "=r"(r) : : "$2","$4"); r; })
#define SP_LB_A3D2(off) ({ register s32 r asm("$2"); __asm__ volatile("lb %0,%1($3)" : "=r"(r) : "i"(off), "r"(SP_r3)); r; })
#define SP_LB_T2_2(ch, k) ({ register s32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #ch "($2)\n\tlb $2," #k "($2)" : "=r"(r) : : "2"); r; })
#define SP_LI_T30(i) ({ register u32 r asm("$30"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_LHW0_B2D3W23(off) ({ register s32 r asm("$23"); __asm__ volatile("lui $2,0x7000\n\tlh $3," #off "($2)\n\tdsll32 $23,$3,0x10\n\tdsra32 $23,$23,0x10" : "=r"(r) : : "$2","$3"); r; })
#define SP_ANDII_T22(a, i) ({ register u32 r asm("$22"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T6(a, i) ({ register u32 r asm("$6"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ANDII_T19(a, i) ({ register u32 r asm("$19"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_LW_B2D5(off) ({ register u32 r asm("$5"); __asm__ volatile("lui $2,0x7000\n\tlw $5," #off "($2)" : "=r"(r)); r; })
#define SP_NEGU_T4(a) ({ register u32 r asm("$4"); __asm__ volatile("subu %0,$0,%1" : "=r"(r) : "r"(a)); r; })
#define SP_LI_T18(i) ({ register u32 r asm("$18"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_LHW0_B2D2W17(off) ({ register s32 r asm("$17"); __asm__ volatile("lui $2,0x7000\n\tlh $2," #off "($2)\n\tdsll32 $17,$2,0x10\n\tdsra32 $17,$17,0x10" : "=r"(r) : : "$2","$2"); r; })
#define SP_LI_T5(i) ({ register u32 r asm("$5"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_LH_T2_4(ch, k) ({ register s32 r asm("$4"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #ch "($2)\n\tlh $4," #k "($2)" : "=r"(r) : : "2"); r; })
#define SP_SUBU2_T3(a, b) ({ register u32 r asm("$3"); __asm__ volatile("subu %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_AND2_T30(a, b) ({ register u32 r asm("$30"); __asm__ volatile("and %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_AND2_T22(a, b) ({ register u32 r asm("$22"); __asm__ volatile("and %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_LHW0_B2D20W2(off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlh $20," #off "($2)\n\tdsll32 $2,$20,0x10\n\tdsra32 $2,$2,0x10" : "=r"(r) : : "$2","$20"); r; })
#define SP_SUBU2_T4(a, b) ({ register u32 r asm("$4"); __asm__ volatile("subu %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_OR2_T16(a, b) ({ register u32 r asm("$16"); __asm__ volatile("or %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_LHW0_B2D2W3(off) ({ register s32 r asm("$3"); __asm__ volatile("lui $2,0x7000\n\tlh $2," #off "($2)\n\tdsll32 $3,$2,0x10\n\tdsra32 $3,$3,0x10" : "=r"(r) : : "$2","$2"); r; })
#define SP_SB0_P4(pexp, off) ({ register u32 _p asm("$4") = (u32)(pexp); __asm__ volatile("sb $0," #off "($4)" : : : "memory"); })
#define SP_SH0_P3(pexp, off) ({ register u32 _p asm("$3") = (u32)(pexp); __asm__ volatile("sh $0," #off "($3)" : : : "memory"); })

register u32 SP_r30 asm("$30");
register u32 SP_r23 asm("$23");
register u32 SP_r22 asm("$22");
register u32 SP_r21 asm("$21");
register u32 SP_r19 asm("$19");
register u32 SP_r18 asm("$18");
register u32 SP_r17 asm("$17");
register u32 SP_r16 asm("$16");
register u32 SP_r20 asm("$20");
void func_004C0D70(void)
{
    register u32 SP_a0 asm("$4");
    register u32 SP_a1 asm("$5");
    register u32 SP_a2 asm("$6");
    register u32 SP_r2 asm("$2");
    register u32 SP_r3 asm("$3");
    register u32 SP_r5 asm("$5");
    register u32 SP_r4 asm("$4");
    u32 SP_rv1;
    volatile u32 w0;
    volatile u32 w1;
    volatile u32 w2;
    volatile u32 w3;
    volatile u32 w4;
    volatile u32 w5;
    volatile u32 w6;
    volatile u32 w7;
    volatile u32 w8;
    volatile u32 w9;
    volatile u32 w10;
    volatile u32 w11;
    volatile u32 w12;
    volatile u32 w13;
    volatile u32 w14;
    volatile u32 w15;
    volatile u32 w16;
    volatile u32 w17;
    volatile u32 w18;
    volatile u32 w19;
    volatile u32 w20;
    volatile u32 w21;
    volatile u32 w22;
    volatile u32 w23;
    volatile u32 w24;
    volatile u32 w25;
    volatile u32 w26;
    volatile u32 w27;
    volatile u32 w28;
    volatile u32 w29;
    volatile u32 w30;
    volatile u32 w31;
    volatile u32 w32;
    volatile u32 w33;
    volatile u32 w34;
    volatile u32 w35;
    volatile u32 w36;
    volatile u32 w37;
    volatile u32 w38;
    volatile u32 w39;
    volatile u32 w40;
    volatile u32 w41;
    volatile u32 w42;
    volatile u32 w43;
    volatile u32 w44;
    volatile u32 w45;
    volatile u32 w46;
    volatile u32 w47;
    volatile u32 w48;
    volatile u32 w49;
    volatile u32 w50;
    volatile u32 w51;
    volatile u32 w52;
    volatile u32 w53;
    volatile u32 w54;
    volatile u32 w55;
    __asm__ volatile("#SPRA 0x90");
    __asm__ volatile("#SQORIG K=384;P=29:-384,31:144,30:128,23:112,22:96,21:80,20:64,19:48,18:32,17:16,16:0;E=29:384,31:144,30:128,23:112,22:96,21:80,20:64,19:48,18:32,17:16,16:0");
    __asm__ volatile(".word 0x7FBE0080\n\t.word 0x7FB70070\n\t.word 0x7FB60060\n\t.word 0x7FB50050\n\t.word 0x7FB40040\n\t.word 0x7FB30030\n\t.word 0x7FB20020\n\t.word 0x7FB10010\n\t.word 0x7FB00000");
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LH_T2_4(0x1110, 0x2)));
    SP_SH_R2(0x1124, SP_a0);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LB_T2_2(0x1118, 0xD3)));
    SP_W8TO(SP_r3, SP_r2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r3, 16)));
    SP_SW_R2(0x1150, SP_r3);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1150)));
    if (!(SP_a0)) {
        SP_SW0_R2(0x1158);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1118)));
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LB_A3D2(0xB9)));
        SP_W8TO(SP_r3, SP_r2);
        SP_SW_R2(0x1150, SP_r3);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1150)));
        if (SP_r3) {
            SP_SW0_R2(0x1128);
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LI_T2(11)));
            __asm__ volatile("sw %0,0x17C($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D2W2(0x1124)));
            __asm__ volatile("sw %0,0x178($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x178($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("lw %0,0x17C($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_SUBU2_T3(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r3, 65535)));
            __asm__ volatile("sw %0,0x174($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x178($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x17C($sp)" : "=r"(SP_r5) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r5, SP_r3)));
            __asm__ volatile("lw %0,0x178($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r3)));
            __asm__ volatile("lw %0,0x174($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("" : "=r"(SP_r30) : "0"(SP_AND2_T30(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_OR2_T3(SP_a0, SP_r30)));
            __asm__ volatile("lw %0,0x17C($sp)" : "=r"(SP_r23) :: "memory");
            __asm__ volatile("lw %0,0x174($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r22) : "0"(SP_AND2_T22(SP_r23, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_r22, SP_r3)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
            __asm__ volatile("sw %0,0x16C($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x174($sp)" : "=r"(SP_r5) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_NOT2_T4(SP_r5)));
            __asm__ volatile("lw %0,0x17C($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x178($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_AND2_T6(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_a0, SP_a2)));
            __asm__ volatile("lw %0,0x178($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r3)));
            __asm__ volatile("lw %0,0x17C($sp)" : "=r"(SP_r4) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r4, SP_r2)));
            __asm__ volatile("lw %0,0x174($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a1, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
            __asm__ volatile("sw %0,0x170($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x16C($sp)" : "=r"(SP_r3) :: "memory");
            if (SP_r3) {
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                SP_SW_R2(0x1158, SP_r3);
                __asm__ volatile("" : : : "memory");
                goto SP_fe11;
            } else {
                SP_SW0_R2(0x1158);
                SP_fe11: ;
            }
            __asm__ volatile("lw %0,0x174($sp)" : "=r"(SP_r2) :: "memory");
            SP_W16TO(SP_r3, SP_r2);
            SP_W16TO(SP_r3, SP_r3);
            SP_SW_R2(0x1150, SP_r3);
            __asm__ volatile("lw %0,0x170($sp)" : "=r"(SP_r2) :: "memory");
            if (SP_r2) {
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1150)));
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_r3)));
                SP_SW_R2(0x1150, SP_r3);
            }
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1158)));
            if ((s32)(SP_r3) < 0) {
                goto SP_fe10;
            }
            __asm__ volatile("" : "=r"(SP_r21) : "0"(SP_LI_T21(2)));
            SP_SW_R2(0x1128, SP_r21);
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LI_T2(16)));
            __asm__ volatile("sw %0,0x168($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D20W2(0x1124)));
            __asm__ volatile("sw %0,0x164($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x164($sp)" : "=r"(SP_r19) :: "memory");
            __asm__ volatile("lw %0,0x168($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_SUBU2_T4(SP_r19, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_a0, 65535)));
            __asm__ volatile("sw %0,0x160($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x164($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r3)));
            __asm__ volatile("lw %0,0x168($sp)" : "=r"(SP_r5) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r5, SP_r2)));
            __asm__ volatile("lw %0,0x164($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x160($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r2, SP_r3)));
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_OR2_T4(SP_a0, SP_a1)));
            __asm__ volatile("lw %0,0x168($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("lw %0,0x160($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_r2, SP_a0)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
            __asm__ volatile("sw %0,0x158($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x160($sp)" : "=r"(SP_r5) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_NOT2_T4(SP_r5)));
            __asm__ volatile("lw %0,0x168($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x164($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_a0, SP_a1)));
            __asm__ volatile("lw %0,0x164($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x168($sp)" : "=r"(SP_r18) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r18, SP_r3)));
            __asm__ volatile("lw %0,0x160($sp)" : "=r"(SP_r17) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r17, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r16) : "0"(SP_OR2_T16(SP_a0, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r16, 32768)));
            __asm__ volatile("sw %0,0x15C($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x158($sp)" : "=r"(SP_r4) :: "memory");
            if (SP_r4) {
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                SP_SW_R2(0x1158, SP_r3);
                __asm__ volatile("" : : : "memory");
                goto SP_fe12;
            } else {
                SP_SW0_R2(0x1158);
                SP_fe12: ;
            }
            __asm__ volatile("lw %0,0x160($sp)" : "=r"(SP_r2) :: "memory");
            SP_W16TO(SP_a0, SP_r2);
            SP_W16TO(SP_r3, SP_a0);
            SP_SW_R2(0x1150, SP_r3);
            __asm__ volatile("lw %0,0x15C($sp)" : "=r"(SP_r2) :: "memory");
            if (SP_r2) {
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1150)));
                __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_NEGU_T4(SP_r3)));
                SP_SW_R2(0x1150, SP_a0);
            }
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1158)));
            if ((s32)(SP_r3) < 0) {
                goto SP_fe10;
            }
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(4)));
            SP_SW_R2(0x1128, SP_r3);
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(21)));
            __asm__ volatile("sw %0,0x154($sp)" :: "r"(SP_a0) : "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D2W2(0x1124)));
            __asm__ volatile("sw %0,0x150($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x150($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("lw %0,0x154($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 65535)));
            __asm__ volatile("sw %0,0x14C($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x150($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r3)));
            __asm__ volatile("lw %0,0x154($sp)" : "=r"(SP_r5) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r5, SP_r2)));
            __asm__ volatile("lw %0,0x150($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x14C($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r2, SP_r3)));
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_OR2_T4(SP_a0, SP_a1)));
            __asm__ volatile("lw %0,0x154($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("lw %0,0x14C($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_r2, SP_a0)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
            __asm__ volatile("sw %0,0x144($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x14C($sp)" : "=r"(SP_r5) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_NOT2_T4(SP_r5)));
            __asm__ volatile("lw %0,0x154($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x150($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_a0, SP_a1)));
            __asm__ volatile("lw %0,0x150($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x154($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r2, SP_r3)));
            __asm__ volatile("lw %0,0x14C($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a0, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
            __asm__ volatile("sw %0,0x148($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x144($sp)" : "=r"(SP_r3) :: "memory");
            if (SP_r3) {
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                SP_SW_R2(0x1158, SP_r3);
                __asm__ volatile("" : : : "memory");
                goto SP_fe13;
            } else {
                SP_SW0_R2(0x1158);
                SP_fe13: ;
            }
            __asm__ volatile("lw %0,0x14C($sp)" : "=r"(SP_r2) :: "memory");
            SP_W16TO(SP_r3, SP_r2);
            SP_W16TO(SP_r3, SP_r3);
            SP_SW_R2(0x1150, SP_r3);
            __asm__ volatile("lw %0,0x148($sp)" : "=r"(SP_r2) :: "memory");
            if (SP_r2) {
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1150)));
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_r3)));
                SP_SW_R2(0x1150, SP_r3);
            }
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1158)));
            if ((s32)(SP_r3) < 0) {
                goto SP_fe10;
            }
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(6)));
            SP_SW_R2(0x1128, SP_r3);
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LI_T2(26)));
            __asm__ volatile("sw %0,0x140($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LHW0_B2D2W3(0x1124)));
            __asm__ volatile("sw %0,0x13C($sp)" :: "r"(SP_r3) : "memory");
            __asm__ volatile("lw %0,0x13C($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("lw %0,0x140($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 65535)));
            __asm__ volatile("sw %0,0x138($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x13C($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x140($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r2, SP_r3)));
            __asm__ volatile("lw %0,0x13C($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x138($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r2, SP_r3)));
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_OR2_T4(SP_a0, SP_a1)));
            __asm__ volatile("lw %0,0x140($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("lw %0,0x138($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_OR2_T4(SP_r2, SP_a0)));
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_a0, 32768)));
            __asm__ volatile("sw %0,0x130($sp)" :: "r"(SP_r3) : "memory");
            __asm__ volatile("lw %0,0x138($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_NOT2_T5(SP_r2)));
            __asm__ volatile("lw %0,0x140($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x13C($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r3, SP_r2)));
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_a1, SP_a0)));
            __asm__ volatile("lw %0,0x13C($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
            __asm__ volatile("lw %0,0x140($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r2, SP_r3)));
            __asm__ volatile("lw %0,0x138($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r2, SP_a0)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a1, SP_r3)));
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 32768)));
            __asm__ volatile("sw %0,0x134($sp)" :: "r"(SP_r3) : "memory");
            __asm__ volatile("lw %0,0x130($sp)" : "=r"(SP_r2) :: "memory");
            if (SP_r2) {
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                SP_SW_R2(0x1158, SP_r3);
                __asm__ volatile("" : : : "memory");
                goto SP_fe14;
            } else {
                SP_SW0_R2(0x1158);
                SP_fe14: ;
            }
            __asm__ volatile("lw %0,0x138($sp)" : "=r"(SP_r2) :: "memory");
            SP_W16TO(SP_r2, SP_r2);
            SP_W16TO(SP_r3, SP_r2);
            SP_SW_R2(0x1150, SP_r3);
            __asm__ volatile("lw %0,0x134($sp)" : "=r"(SP_r3) :: "memory");
            if (SP_r3) {
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_r2)));
                SP_SW_R2(0x1150, SP_r3);
            }
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1158)));
            if ((s32)(SP_r3) < 0) {
                goto SP_fe10;
            }
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(8)));
            SP_SW_R2(0x1128, SP_r3);
        } else {
            goto SP_xj2;
        }
        __asm__ volatile("" : : : "memory");
        goto SP_fe10;
    } else {
        SP_xj2: ;
        SP_SW0_R2(0x1128);
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LI_T2(121)));
        __asm__ volatile("sw %0,0x12C($sp)" :: "r"(SP_r2) : "memory");
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D3W2(0x1124)));
        __asm__ volatile("sw %0,0x128($sp)" :: "r"(SP_r2) : "memory");
        __asm__ volatile("lw %0,0x128($sp)" : "=r"(SP_r3) :: "memory");
        __asm__ volatile("lw %0,0x12C($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r3, SP_r2)));
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 65535)));
        __asm__ volatile("sw %0,0x124($sp)" :: "r"(SP_r2) : "memory");
        __asm__ volatile("lw %0,0x128($sp)" : "=r"(SP_r3) :: "memory");
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r3)));
        __asm__ volatile("lw %0,0x12C($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r2, SP_r3)));
        __asm__ volatile("lw %0,0x128($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
        __asm__ volatile("lw %0,0x124($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_OR2_T4(SP_a0, SP_r2)));
        __asm__ volatile("lw %0,0x12C($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("lw %0,0x124($sp)" : "=r"(SP_r3) :: "memory");
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_OR2_T3(SP_r2, SP_a0)));
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r3, 32768)));
        __asm__ volatile("sw %0,0x11C($sp)" :: "r"(SP_r2) : "memory");
        __asm__ volatile("lw %0,0x124($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_NOT2_T4(SP_r2)));
        __asm__ volatile("lw %0,0x12C($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_NOT2_T5(SP_r2)));
        __asm__ volatile("lw %0,0x128($sp)" : "=r"(SP_r3) :: "memory");
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_a1, SP_r3)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_a0, SP_r2)));
        __asm__ volatile("lw %0,0x128($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
        __asm__ volatile("lw %0,0x12C($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r2, SP_r3)));
        __asm__ volatile("lw %0,0x124($sp)" : "=r"(SP_r2) :: "memory");
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a0, SP_r2)));
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
        __asm__ volatile("sw %0,0x120($sp)" :: "r"(SP_r2) : "memory");
        __asm__ volatile("lw %0,0x11C($sp)" : "=r"(SP_r2) :: "memory");
        if (SP_r2) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
            SP_SW_R2(0x1158, SP_a0);
            __asm__ volatile("" : : : "memory");
            goto SP_fe1;
        } else {
            SP_SW0_R2(0x1158);
            SP_fe1: ;
        }
        __asm__ volatile("lw %0,0x124($sp)" : "=r"(SP_r2) :: "memory");
        SP_W16TO(SP_r2, SP_r2);
        SP_W16TO(SP_r3, SP_r2);
        SP_SW_R2(0x1150, SP_r3);
        __asm__ volatile("lw %0,0x120($sp)" : "=r"(SP_r3) :: "memory");
        if (SP_r3) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1150)));
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_a0)));
            SP_SW_R2(0x1150, SP_r3);
        }
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1158)));
        if ((s32)(SP_r2) >= 0) {
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(2)));
            SP_SW_R2(0x1128, SP_r3);
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(241)));
            __asm__ volatile("sw %0,0x118($sp)" :: "r"(SP_r3) : "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D2W2(0x1124)));
            __asm__ volatile("sw %0,0x114($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x114($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("lw %0,0x118($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r2, SP_r3)));
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 65535)));
            __asm__ volatile("sw %0,0x110($sp)" :: "r"(SP_r3) : "memory");
            __asm__ volatile("lw %0,0x114($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r2)));
            __asm__ volatile("lw %0,0x118($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r3, SP_r2)));
            __asm__ volatile("lw %0,0x114($sp)" : "=r"(SP_r4) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r4)));
            __asm__ volatile("lw %0,0x110($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r2, SP_r3)));
            __asm__ volatile("" : "=r"(SP_r30) : "0"(SP_OR2_T30(SP_a1, SP_r3)));
            __asm__ volatile("lw %0,0x118($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("lw %0,0x110($sp)" : "=r"(SP_r23) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_r23)));
            __asm__ volatile("" : "=r"(SP_r22) : "0"(SP_OR2_T22(SP_r2, SP_r30)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r22, 32768)));
            __asm__ volatile("sw %0,0x108($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x110($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_NOT2_T5(SP_r2)));
            __asm__ volatile("lw %0,0x118($sp)" : "=r"(SP_r4) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r4)));
            __asm__ volatile("lw %0,0x114($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
            __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_AND2_T6(SP_a1, SP_r2)));
            __asm__ volatile("lw %0,0x114($sp)" : "=r"(SP_r5) :: "memory");
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r5)));
            __asm__ volatile("lw %0,0x118($sp)" : "=r"(SP_r2) :: "memory");
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r2, SP_r3)));
            __asm__ volatile("lw %0,0x110($sp)" : "=r"(SP_r3) :: "memory");
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_a0)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a2, SP_r2)));
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
            __asm__ volatile("sw %0,0x10C($sp)" :: "r"(SP_r2) : "memory");
            __asm__ volatile("lw %0,0x108($sp)" : "=r"(SP_r2) :: "memory");
            if (SP_r2) {
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                SP_SW_R2(0x1158, SP_r3);
                __asm__ volatile("" : : : "memory");
                goto SP_fe2;
            } else {
                SP_SW0_R2(0x1158);
                SP_fe2: ;
            }
            __asm__ volatile("lw %0,0x110($sp)" : "=r"(SP_r3) :: "memory");
            SP_W16TO(SP_r2, SP_r3);
            SP_W16TO(SP_r3, SP_r2);
            SP_SW_R2(0x1150, SP_r3);
            __asm__ volatile("lw %0,0x10C($sp)" : "=r"(SP_r3) :: "memory");
            if (SP_r3) {
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_r2)));
                SP_SW_R2(0x1150, SP_r3);
            }
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1158)));
            if ((s32)(SP_r3) >= 0) {
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(4)));
                SP_SW_R2(0x1128, SP_r3);
                __asm__ volatile("" : "=r"(SP_r21) : "0"(SP_LI_T21(481)));
                __asm__ volatile("sw %0,0x104($sp)" :: "r"(SP_r21) : "memory");
                __asm__ volatile("" : "=r"(SP_r20) : "0"(SP_LHW0_B2D2W20(0x1124)));
                __asm__ volatile("sw %0,0x100($sp)" :: "r"(SP_r20) : "memory");
                __asm__ volatile("lw %0,0x100($sp)" : "=r"(SP_r2) :: "memory");
                __asm__ volatile("lw %0,0x104($sp)" : "=r"(SP_r19) :: "memory");
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r2, SP_r19)));
                __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r2, 65535)));
                __asm__ volatile("sw %0,0xFC($sp)" :: "r"(SP_a0) : "memory");
                __asm__ volatile("lw %0,0x100($sp)" : "=r"(SP_r2) :: "memory");
                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
                __asm__ volatile("lw %0,0x104($sp)" : "=r"(SP_r2) :: "memory");
                __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r2, SP_r3)));
                __asm__ volatile("lw %0,0x100($sp)" : "=r"(SP_r4) :: "memory");
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r4)));
                __asm__ volatile("lw %0,0xFC($sp)" : "=r"(SP_r3) :: "memory");
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_r2)));
                __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_OR2_T5(SP_a1, SP_r2)));
                __asm__ volatile("lw %0,0x104($sp)" : "=r"(SP_r4) :: "memory");
                __asm__ volatile("lw %0,0xFC($sp)" : "=r"(SP_r3) :: "memory");
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r4, SP_r3)));
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_r2, SP_a1)));
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
                __asm__ volatile("sw %0,0xF4($sp)" :: "r"(SP_r2) : "memory");
                __asm__ volatile("lw %0,0xFC($sp)" : "=r"(SP_r2) :: "memory");
                __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_NOT2_T5(SP_r2)));
                __asm__ volatile("lw %0,0x104($sp)" : "=r"(SP_r4) :: "memory");
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r4)));
                __asm__ volatile("lw %0,0x100($sp)" : "=r"(SP_r3) :: "memory");
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
                __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_a1, SP_r2)));
                __asm__ volatile("lw %0,0x100($sp)" : "=r"(SP_r4) :: "memory");
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r4)));
                __asm__ volatile("lw %0,0x104($sp)" : "=r"(SP_r3) :: "memory");
                __asm__ volatile("" : "=r"(SP_r18) : "0"(SP_AND2_T18(SP_r3, SP_r2)));
                __asm__ volatile("lw %0,0xFC($sp)" : "=r"(SP_r2) :: "memory");
                __asm__ volatile("" : "=r"(SP_r17) : "0"(SP_AND2_T17(SP_r2, SP_r18)));
                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a1, SP_r17)));
                __asm__ volatile("" : "=r"(SP_r16) : "0"(SP_ANDII_T16(SP_r2, 32768)));
                __asm__ volatile("sw %0,0xF8($sp)" :: "r"(SP_r16) : "memory");
                __asm__ volatile("lw %0,0xF4($sp)" : "=r"(SP_r2) :: "memory");
                if (SP_r2) {
                    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
                    SP_SW_R2(0x1158, SP_a0);
                    __asm__ volatile("" : : : "memory");
                    goto SP_fe3;
                } else {
                    SP_SW0_R2(0x1158);
                    SP_fe3: ;
                }
                __asm__ volatile("lw %0,0xFC($sp)" : "=r"(SP_r3) :: "memory");
                SP_W16TO(SP_r2, SP_r3);
                SP_W16TO(SP_a0, SP_r2);
                SP_SW_R2(0x1150, SP_a0);
                __asm__ volatile("lw %0,0xF8($sp)" : "=r"(SP_r3) :: "memory");
                if (SP_r3) {
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_r2)));
                    SP_SW_R2(0x1150, SP_r3);
                }
                __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1158)));
                if ((s32)(SP_a0) >= 0) {
                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(6)));
                    SP_SW_R2(0x1128, SP_r3);
                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(961)));
                    __asm__ volatile("sw %0,0xF0($sp)" :: "r"(SP_r3) : "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D4W2(0x1124)));
                    __asm__ volatile("sw %0,0xEC($sp)" :: "r"(SP_r2) : "memory");
                    __asm__ volatile("lw %0,0xEC($sp)" : "=r"(SP_r2) :: "memory");
                    __asm__ volatile("lw %0,0xF0($sp)" : "=r"(SP_r3) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r2, SP_r3)));
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 65535)));
                    __asm__ volatile("sw %0,0xE8($sp)" :: "r"(SP_r2) : "memory");
                    __asm__ volatile("lw %0,0xEC($sp)" : "=r"(SP_r2) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
                    __asm__ volatile("lw %0,0xF0($sp)" : "=r"(SP_r2) :: "memory");
                    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r2, SP_r3)));
                    __asm__ volatile("lw %0,0xEC($sp)" : "=r"(SP_r4) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r4)));
                    __asm__ volatile("lw %0,0xE8($sp)" : "=r"(SP_r3) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_r2)));
                    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_OR2_T5(SP_a1, SP_r2)));
                    __asm__ volatile("lw %0,0xF0($sp)" : "=r"(SP_r4) :: "memory");
                    __asm__ volatile("lw %0,0xE8($sp)" : "=r"(SP_r3) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r4, SP_r3)));
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_r2, SP_a1)));
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
                    __asm__ volatile("sw %0,0xE0($sp)" :: "r"(SP_r2) : "memory");
                    __asm__ volatile("lw %0,0xE8($sp)" : "=r"(SP_r2) :: "memory");
                    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_NOT2_T5(SP_r2)));
                    __asm__ volatile("lw %0,0xF0($sp)" : "=r"(SP_r4) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r4)));
                    __asm__ volatile("lw %0,0xEC($sp)" : "=r"(SP_r3) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
                    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_a1, SP_r2)));
                    __asm__ volatile("lw %0,0xEC($sp)" : "=r"(SP_r4) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r4)));
                    __asm__ volatile("lw %0,0xF0($sp)" : "=r"(SP_r3) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_r2)));
                    __asm__ volatile("lw %0,0xE8($sp)" : "=r"(SP_r3) :: "memory");
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_r2)));
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a1, SP_r2)));
                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
                    __asm__ volatile("sw %0,0xE4($sp)" :: "r"(SP_r2) : "memory");
                    __asm__ volatile("lw %0,0xE0($sp)" : "=r"(SP_r2) :: "memory");
                    if (SP_r2) {
                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                        SP_SW_R2(0x1158, SP_r3);
                        __asm__ volatile("" : : : "memory");
                        goto SP_fe4;
                    } else {
                        SP_SW0_R2(0x1158);
                        SP_fe4: ;
                    }
                    __asm__ volatile("lw %0,0xE8($sp)" : "=r"(SP_r3) :: "memory");
                    SP_W16TO(SP_r2, SP_r3);
                    SP_W16TO(SP_r3, SP_r2);
                    SP_SW_R2(0x1150, SP_r3);
                    __asm__ volatile("lw %0,0xE4($sp)" : "=r"(SP_r3) :: "memory");
                    if (SP_r3) {
                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_r2)));
                        SP_SW_R2(0x1150, SP_r3);
                    }
                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1158)));
                    if ((s32)(SP_r3) >= 0) {
                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(8)));
                        SP_SW_R2(0x1128, SP_r3);
                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1118)));
                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LB_A3D2(0xD3)));
                        SP_W8TO(SP_r2, SP_r2);
                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 2)));
                        SP_SW_R2(0x1150, SP_r3);
                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1150)));
                        if (!(SP_r3)) {
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LI_T2(1441)));
                            __asm__ volatile("sw %0,0xDC($sp)" :: "r"(SP_r2) : "memory");
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D2W2(0x1124)));
                            __asm__ volatile("sw %0,0xD8($sp)" :: "r"(SP_r2) : "memory");
                            __asm__ volatile("lw %0,0xD8($sp)" : "=r"(SP_r2) :: "memory");
                            __asm__ volatile("lw %0,0xDC($sp)" : "=r"(SP_r3) :: "memory");
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r2, SP_r3)));
                            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r2, 65535)));
                            __asm__ volatile("sw %0,0xD4($sp)" :: "r"(SP_a0) : "memory");
                            __asm__ volatile("lw %0,0xD8($sp)" : "=r"(SP_r2) :: "memory");
                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
                            __asm__ volatile("lw %0,0xDC($sp)" : "=r"(SP_r2) :: "memory");
                            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r2, SP_r3)));
                            __asm__ volatile("lw %0,0xD8($sp)" : "=r"(SP_r4) :: "memory");
                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r4)));
                            __asm__ volatile("lw %0,0xD4($sp)" : "=r"(SP_r2) :: "memory");
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
                            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_OR2_T4(SP_a1, SP_r2)));
                            __asm__ volatile("lw %0,0xDC($sp)" : "=r"(SP_r3) :: "memory");
                            __asm__ volatile("lw %0,0xD4($sp)" : "=r"(SP_r2) :: "memory");
                            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r3, SP_r2)));
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a1, SP_a0)));
                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 32768)));
                            __asm__ volatile("sw %0,0xCC($sp)" :: "r"(SP_r3) : "memory");
                            __asm__ volatile("lw %0,0xD4($sp)" : "=r"(SP_r2) :: "memory");
                            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_NOT2_T4(SP_r2)));
                            __asm__ volatile("lw %0,0xDC($sp)" : "=r"(SP_r5) :: "memory");
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r5)));
                            __asm__ volatile("lw %0,0xD8($sp)" : "=r"(SP_r3) :: "memory");
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
                            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_a0, SP_r2)));
                            __asm__ volatile("lw %0,0xD8($sp)" : "=r"(SP_r2) :: "memory");
                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
                            __asm__ volatile("lw %0,0xDC($sp)" : "=r"(SP_r2) :: "memory");
                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r2, SP_r3)));
                            __asm__ volatile("lw %0,0xD4($sp)" : "=r"(SP_r2) :: "memory");
                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r2, SP_r3)));
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a0, SP_r3)));
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
                            __asm__ volatile("sw %0,0xD0($sp)" :: "r"(SP_r2) : "memory");
                            __asm__ volatile("lw %0,0xCC($sp)" : "=r"(SP_r3) :: "memory");
                            if (SP_r3) {
                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                                SP_SW_R2(0x1158, SP_r3);
                                __asm__ volatile("" : : : "memory");
                                goto SP_fe5;
                            } else {
                                SP_SW0_R2(0x1158);
                                SP_fe5: ;
                            }
                            __asm__ volatile("lw %0,0xD4($sp)" : "=r"(SP_r2) :: "memory");
                            SP_W16TO(SP_r3, SP_r2);
                            SP_W16TO(SP_r3, SP_r3);
                            SP_SW_R2(0x1150, SP_r3);
                            __asm__ volatile("lw %0,0xD0($sp)" : "=r"(SP_r3) :: "memory");
                            if (SP_r3) {
                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_r2)));
                                SP_SW_R2(0x1150, SP_r3);
                            }
                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1158)));
                            if ((s32)(SP_r2) >= 0) {
                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(10)));
                                SP_SW_R2(0x1128, SP_r3);
                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LB_T2_2(0x1118, 0xD3)));
                                SP_W8TO(SP_r2, SP_r2);
                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 1)));
                                SP_SW_R2(0x1150, SP_r3);
                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1150)));
                                if (!(SP_r3)) {
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LI_T2(1921)));
                                    __asm__ volatile("sw %0,0xC8($sp)" :: "r"(SP_r2) : "memory");
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D4W2(0x1124)));
                                    __asm__ volatile("sw %0,0xC4($sp)" :: "r"(SP_r2) : "memory");
                                    __asm__ volatile("lw %0,0xC4($sp)" : "=r"(SP_r3) :: "memory");
                                    __asm__ volatile("lw %0,0xC8($sp)" : "=r"(SP_r2) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r3, SP_r2)));
                                    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r2, 65535)));
                                    __asm__ volatile("sw %0,0xC0($sp)" :: "r"(SP_a0) : "memory");
                                    __asm__ volatile("lw %0,0xC4($sp)" : "=r"(SP_r2) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r2)));
                                    __asm__ volatile("lw %0,0xC8($sp)" : "=r"(SP_r2) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r2, SP_r3)));
                                    __asm__ volatile("lw %0,0xC4($sp)" : "=r"(SP_r2) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r2)));
                                    __asm__ volatile("lw %0,0xC0($sp)" : "=r"(SP_r4) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r4, SP_r2)));
                                    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_OR2_T5(SP_r3, SP_r2)));
                                    __asm__ volatile("lw %0,0xC8($sp)" : "=r"(SP_r3) :: "memory");
                                    __asm__ volatile("lw %0,0xC0($sp)" : "=r"(SP_r2) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r3, SP_r2)));
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a0, SP_a1)));
                                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 32768)));
                                    __asm__ volatile("sw %0,0xB8($sp)" :: "r"(SP_r3) : "memory");
                                    __asm__ volatile("lw %0,0xC0($sp)" : "=r"(SP_r2) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_NOT2_T4(SP_r2)));
                                    __asm__ volatile("lw %0,0xC8($sp)" : "=r"(SP_r2) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r2)));
                                    __asm__ volatile("lw %0,0xC4($sp)" : "=r"(SP_r3) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r2, SP_r3)));
                                    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_a0, SP_r3)));
                                    __asm__ volatile("lw %0,0xC4($sp)" : "=r"(SP_r3) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r3)));
                                    __asm__ volatile("lw %0,0xC8($sp)" : "=r"(SP_r3) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r3, SP_r2)));
                                    __asm__ volatile("lw %0,0xC0($sp)" : "=r"(SP_r2) :: "memory");
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r2, SP_r3)));
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a0, SP_r2)));
                                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 32768)));
                                    __asm__ volatile("sw %0,0xBC($sp)" :: "r"(SP_r3) : "memory");
                                    __asm__ volatile("lw %0,0xB8($sp)" : "=r"(SP_r2) :: "memory");
                                    if (SP_r2) {
                                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                                        SP_SW_R2(0x1158, SP_r3);
                                        __asm__ volatile("" : : : "memory");
                                        goto SP_fe6;
                                    } else {
                                        SP_SW0_R2(0x1158);
                                        SP_fe6: ;
                                    }
                                    __asm__ volatile("lw %0,0xC0($sp)" : "=r"(SP_r2) :: "memory");
                                    SP_W16TO(SP_r2, SP_r2);
                                    SP_W16TO(SP_r3, SP_r2);
                                    SP_SW_R2(0x1150, SP_r3);
                                    __asm__ volatile("lw %0,0xBC($sp)" : "=r"(SP_r5) :: "memory");
                                    if (SP_r5) {
                                        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1150)));
                                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_a0)));
                                        SP_SW_R2(0x1150, SP_r3);
                                    }
                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1158)));
                                    if ((s32)(SP_r2) >= 0) {
                                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(12)));
                                        SP_SW_R2(0x1128, SP_r3);
                                        __asm__ volatile("" : "=r"(SP_r30) : "0"(SP_LI_T30(2401)));
                                        __asm__ volatile("" : "=r"(SP_r23) : "0"(SP_LHW0_B2D3W23(0x1124)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r23, SP_r30)));
                                        __asm__ volatile("" : "=r"(SP_r22) : "0"(SP_ANDII_T22(SP_r2, 65535)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r23)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r30, SP_r2)));
                                        __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_NOT2_T5(SP_r23)));
                                        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r22, SP_a1)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_r2, SP_a0)));
                                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r30, SP_r22)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_r3, SP_r2)));
                                        __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_ANDII_T6(SP_r2, 32768)));
                                        __asm__ volatile("sw %0,0xB0($sp)" :: "r"(SP_a2) : "memory");
                                        __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_NOT2_T5(SP_r22)));
                                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r30)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r3, SP_r23)));
                                        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_a1, SP_r2)));
                                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r23)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r30, SP_r3)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r22, SP_r2)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a0, SP_r2)));
                                        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
                                        __asm__ volatile("sw %0,0xB4($sp)" :: "r"(SP_r2) : "memory");
                                        __asm__ volatile("lw %0,0xB0($sp)" : "=r"(SP_r3) :: "memory");
                                        if (SP_r3) {
                                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                                            SP_SW_R2(0x1158, SP_r3);
                                            __asm__ volatile("" : : : "memory");
                                            goto SP_fe7;
                                        } else {
                                            SP_SW0_R2(0x1158);
                                            SP_fe7: ;
                                        }
                                        SP_W16TO(SP_r2, SP_r22);
                                        SP_W16TO(SP_r3, SP_r2);
                                        SP_SW_R2(0x1150, SP_r3);
                                        __asm__ volatile("lw %0,0xB4($sp)" : "=r"(SP_r3) :: "memory");
                                        if (SP_r3) {
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
                                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_r2)));
                                            SP_SW_R2(0x1150, SP_r3);
                                        }
                                        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1158)));
                                        if ((s32)(SP_r3) >= 0) {
                                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(14)));
                                            SP_SW_R2(0x1128, SP_r3);
                                            __asm__ volatile("" : "=r"(SP_r21) : "0"(SP_LI_T21(2881)));
                                            __asm__ volatile("" : "=r"(SP_r20) : "0"(SP_LHW0_B2D2W20(0x1124)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r20, SP_r21)));
                                            __asm__ volatile("" : "=r"(SP_r19) : "0"(SP_ANDII_T19(SP_r2, 65535)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r20)));
                                            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r21, SP_r2)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r20)));
                                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r19, SP_r2)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a0, SP_r3)));
                                            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r21, SP_r19)));
                                            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_OR2_T4(SP_a1, SP_r2)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_a0, 32768)));
                                            __asm__ volatile("sw %0,0xA8($sp)" :: "r"(SP_r2) : "memory");
                                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r19)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r21)));
                                            __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_AND2_T5(SP_r2, SP_r20)));
                                            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r3, SP_a1)));
                                            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r20)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r21, SP_r3)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r19, SP_r2)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a0, SP_r2)));
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
                                            __asm__ volatile("sw %0,0xAC($sp)" :: "r"(SP_r2) : "memory");
                                            __asm__ volatile("lw %0,0xA8($sp)" : "=r"(SP_r5) :: "memory");
                                            if (SP_r5) {
                                                __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(-1)));
                                                SP_SW_R2(0x1158, SP_a0);
                                                __asm__ volatile("" : : : "memory");
                                                goto SP_fe8;
                                            } else {
                                                SP_SW0_R2(0x1158);
                                                SP_fe8: ;
                                            }
                                            SP_W16TO(SP_r2, SP_r19);
                                            SP_W16TO(SP_r3, SP_r2);
                                            SP_SW_R2(0x1150, SP_r3);
                                            __asm__ volatile("lw %0,0xAC($sp)" : "=r"(SP_r2) :: "memory");
                                            if (SP_r2) {
                                                __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LW_B2D5(0x1150)));
                                                __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_NEGU_T4(SP_a1)));
                                                SP_SW_R2(0x1150, SP_a0);
                                            }
                                            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1158)));
                                            if ((s32)(SP_r2) >= 0) {
                                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(16)));
                                                SP_SW_R2(0x1128, SP_r3);
                                                __asm__ volatile("" : "=r"(SP_r18) : "0"(SP_LI_T18(3361)));
                                                __asm__ volatile("" : "=r"(SP_r17) : "0"(SP_LHW0_B2D2W17(0x1124)));
                                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_SUBU2_T2(SP_r17, SP_r18)));
                                                __asm__ volatile("" : "=r"(SP_r16) : "0"(SP_ANDII_T16(SP_r2, 65535)));
                                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r17)));
                                                __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_r18, SP_r2)));
                                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r17)));
                                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r16, SP_r3)));
                                                __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_OR2_T4(SP_a0, SP_r2)));
                                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r18, SP_r16)));
                                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_r3, SP_a0)));
                                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 32768)));
                                                __asm__ volatile("sw %0,0xA0($sp)" :: "r"(SP_r3) : "memory");
                                                __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_NOT2_T4(SP_r16)));
                                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NOT2_T3(SP_r18)));
                                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r3, SP_r17)));
                                                __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_AND2_T4(SP_a0, SP_r3)));
                                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_NOT2_T2(SP_r17)));
                                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_AND2_T2(SP_r18, SP_r2)));
                                                __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_AND2_T3(SP_r16, SP_r2)));
                                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_OR2_T2(SP_a0, SP_r3)));
                                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_ANDII_T2(SP_r2, 32768)));
                                                __asm__ volatile("sw %0,0xA4($sp)" :: "r"(SP_r2) : "memory");
                                                __asm__ volatile("lw %0,0xA0($sp)" : "=r"(SP_r2) :: "memory");
                                                if (SP_r2) {
                                                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(-1)));
                                                    SP_SW_R2(0x1158, SP_r3);
                                                    __asm__ volatile("" : : : "memory");
                                                    goto SP_fe9;
                                                } else {
                                                    SP_SW0_R2(0x1158);
                                                    SP_fe9: ;
                                                }
                                                SP_W16TO(SP_r2, SP_r16);
                                                SP_W16TO(SP_a1, SP_r2);
                                                SP_SW_R2(0x1150, SP_a1);
                                                __asm__ volatile("lw %0,0xA4($sp)" : "=r"(SP_r4) :: "memory");
                                                if (SP_r4) {
                                                    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
                                                    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_NEGU_T3(SP_r2)));
                                                    SP_SW_R2(0x1150, SP_r3);
                                                }
                                                __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1158)));
                                                if ((s32)(SP_r2) >= 0) {
                                                    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LI_T5(18)));
                                                    SP_SW_R2(0x1128, SP_a1);
                                                    SP_fe10: ;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
    SP_SB0_P4(SP_a0, 0x0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1110)));
    SP_SH0_P3(SP_r3, 0x2);
    SP_rv1 = func_004C1D50(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("#EXTEPI 7BBE0080,7BB70070,7BB60060,7BB50050,7BB40040,7BB30030,7BB20020,7BB10010,7BB00000");
}
