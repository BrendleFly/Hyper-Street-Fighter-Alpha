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
#define SP_LW_B3D3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #off "($3)" : "=r"(r)); r; })
#define SP_ADDIUI_T4(a, i) ({ register u32 r asm("$4"); __asm__ volatile("addiu %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_LI_T4(i) ({ register u32 r asm("$4"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_SB_P3V4(pexp, off, val) ({ register u32 _v asm("$4") = (u32)(val); register u32 _p asm("$3") = (u32)(pexp); __asm__ volatile("sb %0," #off "($3)" :: "r"(_v) : "memory"); })
#define SP_LW_B3D4(off) ({ register u32 r asm("$4"); __asm__ volatile("lui $3,0x7000\n\tlw $4," #off "($3)" : "=r"(r)); r; })
#define SP_LW_B3D6(off) ({ register u32 r asm("$6"); __asm__ volatile("lui $3,0x7000\n\tlw $6," #off "($3)" : "=r"(r)); r; })
#define SP_LW_B3D5(off) ({ register u32 r asm("$5"); __asm__ volatile("lui $3,0x7000\n\tlw $5," #off "($3)" : "=r"(r)); r; })
#define SP_SW_P5V6(pexp, off, val) ({ register u32 _v asm("$6") = (u32)(val); register u32 _p asm("$5") = (u32)(pexp); __asm__ volatile("sw %0," #off "($5)" :: "r"(_v) : "memory"); })
#define SP_LH_B3D3(off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlh $3," #off "($3)" : "=r"(r)); r; })
#define SP_SH_P4V5(pexp, off, val) ({ register u32 _v asm("$5") = (u32)(val); register u32 _p asm("$4") = (u32)(pexp); __asm__ volatile("sh %0," #off "($4)" :: "r"(_v) : "memory"); })
#define SP_SH_P3V4(pexp, off, val) ({ register u32 _v asm("$4") = (u32)(val); register u32 _p asm("$3") = (u32)(pexp); __asm__ volatile("sh %0," #off "($3)" :: "r"(_v) : "memory"); })

void func_00580E80(void)
{
    register u32 SP_a0 asm("$4");
    register u32 SP_a2 asm("$6");
    register u32 SP_a1 asm("$5");
    register u32 SP_r3 asm("$3");
    SP_SW0_R3(0x1128);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1114)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 28432)));
    SP_SW_R3(0x1100, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1114)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 11264)));
    SP_SW_R3(0x1118, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(8)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1114)));
    SP_SB_P3V4((SP_r3), 0x6EB8, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(7)));
    SP_SH_R3(0x1124, SP_a0);
    SP_fe1: ;
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1118)));
    SP_SW_R3(0x1104, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(31)));
    SP_SH_R3(0x1140, SP_a0);
    SP_fe2: ;
    __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_LW_B3D6(0x1128)));
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LW_B3D5(0x1104)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_a1, 4)));
    SP_SW_R3(0x1104, SP_a0);
    SP_SW_P5V6((SP_a1), 0x0, SP_a2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LH_B3D3(0x1140)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, -1)));
    SP_SH_R3(0x1140, SP_a0);
    SP_W16TO(SP_r3, SP_a0);
    SP_W16TO(SP_r3, SP_r3);
    if ((s32)(SP_r3) >= 0) {
        goto SP_fe2;
    }
    SP_fe3: ;
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(12)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1118)));
    SP_SB_P3V4((SP_r3), 0x8, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1118)));
    SP_W16TO(SP_a1, SP_r3);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1100)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, -2)));
    SP_SW_R3(0x1100, SP_a0);
    SP_SH_P4V5((SP_a0), 0x0, SP_a1);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1118)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 128)));
    SP_SW_R3(0x1118, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LH_B3D3(0x1124)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, -1)));
    SP_SH_R3(0x1124, SP_a0);
    SP_W16TO(SP_r3, SP_a0);
    SP_W16TO(SP_r3, SP_r3);
    if ((s32)(SP_r3) >= 0) {
        goto SP_fe1;
    }
    SP_fe4: ;
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1100)));
    SP_W16TO(SP_a0, SP_r3);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1114)));
    SP_SH_P3V4((SP_r3), 0x6E88, SP_a0);
    __asm__ volatile("#DWRET 3C037000,AC601158,3C037000,8C631118,80630059,3263C,4263F,3C037000,AC641150,3C037000,8C631150,14600058,0,3C037000,AC601158,3C037000,8C631114,80636EB6,3263C,4263F,3C037000,AC641150,3C037000,8C631150,10600049,0,3C037000,8C641114,80836EB6,2463FFFF,A0836EB6,3C037000,8C631114,84636E84,31C3C,31C3F,3064FFFF,3C037000,AC641100,3C037000,84631100,31C3C,31C3F,4610007,0,3C037000,8C641100,3C0300B8,832021,3C037000,AC641100,3C037000,8C651100,24A40002,3C037000,AC641100,84A30000,31C3C,31C3F,3064FFFF,3C037000,AC641110,3C037000,84631110,31C3C,31C3F,4610007,0,3C037000,8C641110,3C0300B8,832021,3C037000,AC641110,3C037000,8C631110,A0600071,3C037000,8C631118,806400D3,3C037000,8C631110,A06400D3,3C037000,AC601158,3C037000,8C631100,3243C,4243F,3C037000,8C631114,A4646E84,41C3C,31C3F,3243C,4243F,3C037000,AC641150,10000057,0,3C037000,AC601158,3C037000,8C631114,80636EB7,3263C,4263F,3C037000,AC641150,3C037000,8C631150,1060004A,0,3C037000,8C641114,80836EB7,2463FFFF,A0836EB7,3C037000,8C631114,84636E86,31C3C,31C3F,3064FFFF,3C037000,AC641100,3C037000,84631100,31C3C,31C3F,4610007,0,3C037000,8C641100,3C0300B8,832021,3C037000,AC641100,3C037000,8C651100,24A40002,3C037000,AC641100,84A30000,31C3C,31C3F,3064FFFF,3C037000,AC641110,3C037000,84631110,31C3C,31C3F,4610007,0,3C037000,8C641110,3C0300B8,832021,3C037000,AC641110,24040002,3C037000,8C631110,A0640071,3C037000,8C631118,806400D3,3C037000,8C631110,A06400D3,3C037000,AC601158,3C037000,8C631100,3243C,4243F,3C037000,8C631114,A4646E86,41C3C,31C3F,3243C,4243F,3C037000,AC641150,3E00008,0,3C037000,AC601124,3C037000,8C641124,3C037000,8C631118,AC640000,3C037000,8C641124,3C037000,8C631118,AC640004,3C037000,8C641124,3C037000,8C631118,AC640008,3C037000,8C641124,3C037000,8C631118,AC64000C,3C037000,80641124,3C037000,8C631118,A0640068,3C037000,80641124,3C037000,8C631118,A064005B,3C037000,80641124,3C037000,8C631118,A0640030,3C037000,84641124,3C037000,8C631118,A4640026,3C037000,8C641124,3C037000,8C631118,AC640028,3C037000,8C641124,3C037000,8C631118,AC64002C,3C037000,80641124,3C037000,8C631118,A06400BD,3C037000,80641124,3C037000,8C631118,A06400D7,3C037000,80641124,3C037000,8C631118,A06400CC,3C037000,80641124,3C037000,8C631118,A06400EE,3C037000,80641124,3C037000,8C631118,A06400EF,3C037000,80641124,3C037000,8C631118,A064003E,3C037000,80641124,3C037000,8C631118,A06400DC,3C037000,8C631118,A06000D3,3C037000,AC601158,3C037000,8C631118,806300BF,3263C,4263F,3C037000,AC641150,3C037000,8C631150,14600031,0,24040008,3C037000,8C631118,A0640008,3C037000,8C631114,84636E84,31C3C,31C3F,3064FFFF,3C037000,AC641100,3C037000,84631100,31C3C,31C3F,4610007,0,3C037000,8C641100,3C0300B8,832021,3C037000,AC641100,3C037000,8C631118,32C3C,52C3F,3C037000,8C631100,2464FFFE,3C037000,AC641100,A4850000,3C037000,8C631100,3243C,4243F,3C037000,8C631114,A4646E84,3C037000,8C641114,80836EB6,24630001,A0836EB6,1000002F,0,24040008,3C037000,8C631118,A0640008,3C037000,8C631114,84636E86,31C3C,31C3F,3064FFFF,3C037000,AC641100,3C037000,84631100,31C3C,31C3F,4610007,0,3C037000,8C641100,3C0300B8,832021,3C037000,AC641100,3C037000,8C631118,32C3C,52C3F,3C037000,8C631100,2464FFFE,3C037000,AC641100,A4850000,3C037000,8C631100,3243C,4243F,3C037000,8C631114,A4646E86,3C037000,8C641114,80836EB7,24630001,A0836EB7,3E00008,0,0,3C037000,AC601158,3C037000,8C631114,80636EB8,3263C,4263F,3C037000,AC641150,3C037000,8C631150,10600040,0,3C037000,8C641114,80836EB8,2463FFFF,A0836EB8,3C037000,8C631114,84636E88,31C3C,31C3F,3064FFFF,3C037000,AC641100,3C037000,84631100,31C3C,31C3F,4610007,0,3C037000,8C641100,3C0300B8,832021,3C037000,AC641100,3C037000,8C651100,24A40002,3C037000,AC641100,84A30000,31C3C,31C3F,3064FFFF,3C037000,AC641110,3C037000,84631110,31C3C,31C3F,4610007,0,3C037000,8C641110,3C0300B8,832021,3C037000,AC641110,3C037000,AC601158,3C037000,8C631100,3243C,4243F,3C037000,8C631114,A4646E88,41C3C,31C3F,3243C,4243F,3C037000,AC641150,3E00008,0,0,0,3C037000,AC601124,3C037000,8C641124,3C037000,8C631118,AC640000,3C037000,8C641124,3C037000,8C631118,AC640004,3C037000,8C641124,3C037000,8C631118,AC640008,3C037000,8C641124,3C037000,8C631118,AC64000C,3C037000,80641124,3C037000,8C631118,A0640030,3C037000,84641124,3C037000,8C631118,A4640026,3C037000,8C641124,3C037000,8C631118,AC640028,3C037000,8C641124,3C037000,8C631118,AC64002C,2404000C,3C037000,8C631118,A0640008,3C037000,80641124,3C037000,8C631118,A0640030,3C037000,8C631114,84636E88,31C3C,31C3F,3064FFFF,3C037000,AC641100,3C037000,84631100,31C3C,31C3F,4610007,0,3C037000,8C641100,3C0300B8,832021,3C037000,AC641100,3C037000,8C631118,32C3C,52C3F,3C037000,8C631100,2464FFFE,3C037000,AC641100,A4850000,3C037000,8C631100,3243C,4243F,3C037000,8C631114,A4646E88,3C037000,8C641114,80836EB8,24630001,A0836EB8,3E00008,0,0,3C037000,AC601158,3C037000,8C631114,80636EB9,3263C,4263F,3C037000,AC641150,3C037000,8C631150,10600040,0,3C037000,8C641114,80836EB9,2463FFFF,A0836EB9,3C037000,8C631114,84636E8A,31C3C,31C3F,3064FFFF,3C037000,AC641100,3C037000,84631100,31C3C,31C3F,4610007,0,3C037000,8C641100,3C0300B8,832021,3C037000,AC641100,3C037000,8C651100,24A40002,3C037000,AC641100,84A30000,31C3C,31C3F,3064FFFF,3C037000,AC641110,3C037000,84631110,31C3C,31C3F,4610007,0,3C037000,8C641110,3C0300B8,832021,3C037000,AC641110,3C037000,AC601158,3C037000,8C631100,3243C,4243F,3C037000,8C631114,A4646E8A,41C3C,31C3F,3243C,4243F,3C037000,AC641150,3E00008,0,0,0");
    return;
}
