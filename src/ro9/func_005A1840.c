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
#define SP_LW_B2D4(off) ({ register u32 r asm("$4"); __asm__ volatile("lui $2,0x7000\n\tlw $4," #off "($2)" : "=r"(r)); r; })
#define SP_LW_B2D3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $2,0x7000\n\tlw $3," #off "($2)" : "=r"(r)); r; })
#define SP_LH_A3D4(off) ({ register s32 r asm("$4"); __asm__ volatile("lh %0,%1($3)" : "=r"(r) : "i"(off), "r"(SP_r3)); r; })
#define SP_ANDII_T3(a, i) ({ register u32 r asm("$3"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_LHW0_B2D4W4(off) ({ register s32 r asm("$4"); __asm__ volatile("lui $2,0x7000\n\tlh %0," #off "($2)\n\tdsll32 %0,%0,0x10\n\tdsra32 %0,%0,0x10" : "=r"(r) : : "$2"); r; })
#define SP_ADDLUI_T4_3(hv, v) ({ register u32 _h asm("$3"); register u32 r asm("$4"); __asm__ volatile("" : "=r"(r) : "r"(v)); __asm__ volatile("lui %0,%1" : "=r"(_h) : "n"(hv)); __asm__ volatile("addu %0,%1,%2" : "=r"(r) : "r"(v), "r"(_h)); r; })
#define SP_LB_A3D4(off) ({ register s32 r asm("$4"); __asm__ volatile("lb %0,%1($3)" : "=r"(r) : "i"(off), "r"(SP_r3)); r; })
#define SP_LH_A4D3(off) ({ register s32 r asm("$3"); __asm__ volatile("lh %0,%1($4)" : "=r"(r) : "i"(off), "r"(SP_a0)); r; })
#define SP_LHW0_B2D3W4(off) ({ register s32 r asm("$4"); __asm__ volatile("lui $2,0x7000\n\tlh $3," #off "($2)\n\tdsll32 $4,$3,0x10\n\tdsra32 $4,$4,0x10" : "=r"(r) : : "$2","$3"); r; })
#define SP_LB_B2D4(off) ({ register s32 r asm("$4"); __asm__ volatile("lui $2,0x7000\n\tlb $4," #off "($2)" : "=r"(r)); r; })
#define SP_LB_B2D2(off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlb $2," #off "($2)" : "=r"(r)); r; })
#define SP_ADDU2_T3(a, b) ({ register u32 r asm("$3"); __asm__ volatile("addu %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_LB_B2D6(off) ({ register s32 r asm("$6"); __asm__ volatile("lui $2,0x7000\n\tlb $6," #off "($2)" : "=r"(r)); r; })
#define SP_ADDU2_T5(a, b) ({ register u32 r asm("$5"); __asm__ volatile("addu %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_LBU_B2D4(off) ({ register u32 r asm("$4"); __asm__ volatile("lui $2,0x7000\n\tlbu $4," #off "($2)" : "=r"(r)); r; })
#define SP_SLLI_T5(a, i) ({ register u32 r asm("$5"); __asm__ volatile("sll %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ADDR_T4(h, l) ({ register u32 r asm("$4"); __asm__ volatile("lui %0,%1\n\taddiu %0,%0,%2" : "=r"(r) : "n"(h), "n"(l)); r; })
#define SP_LW_B2D6(off) ({ register u32 r asm("$6"); __asm__ volatile("lui $2,0x7000\n\tlw $6," #off "($2)" : "=r"(r)); r; })
#define SP_LHW0_B2D5W4(off) ({ register s32 r asm("$4"); __asm__ volatile("lui $2,0x7000\n\tlh $5," #off "($2)\n\tdsll32 $4,$5,0x10\n\tdsra32 $4,$4,0x10" : "=r"(r) : : "$2","$5"); r; })
#define SP_ADDU2_T6(a, b) ({ register u32 r asm("$6"); __asm__ volatile("addu %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_LW_B2D5(off) ({ register u32 r asm("$5"); __asm__ volatile("lui $2,0x7000\n\tlw $5," #off "($2)" : "=r"(r)); r; })
#define SP_ADDIUI_T4(a, i) ({ register u32 r asm("$4"); __asm__ volatile("addiu %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_LH_A3D2(off) ({ register s32 r asm("$2"); __asm__ volatile("lh %0,%1($3)" : "=r"(r) : "i"(off), "r"(SP_r3)); r; })
#define SP_LW_B3D5(off) ({ register u32 r asm("$5"); __asm__ volatile("lui $3,0x7000\n\tlw $5," #off "($3)" : "=r"(r)); r; })
#define SP_SH_P5V2(pexp, off, val) ({ register u32 _v asm("$2") = (u32)(val); register u32 _p asm("$5") = (u32)(pexp); __asm__ volatile("sh %0," #off "($5)" :: "r"(_v) : "memory"); })
#define SP_LW_B2D2(off) ({ register u32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #off "($2)" : "=r"(r)); r; })
#define SP_LH_A2D5(off) ({ register s32 r asm("$5"); __asm__ volatile("lh %0,%1($2)" : "=r"(r) : "i"(off), "r"(SP_r2)); r; })
#define SP_SH_P2V5(pexp, off, val) ({ register u32 _v asm("$5") = (u32)(val); register u32 _p asm("$2") = (u32)(pexp); __asm__ volatile("sh %0," #off "($2)" :: "r"(_v) : "memory"); })
#define SP_LI_T5(i) ({ register u32 r asm("$5"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_ADDIUI_T3(a, i) ({ register u32 r asm("$3"); __asm__ volatile("addiu %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_SH_P4V5(pexp, off, val) ({ register u32 _v asm("$5") = (u32)(val); register u32 _p asm("$4") = (u32)(pexp); __asm__ volatile("sh %0," #off "($4)" :: "r"(_v) : "memory"); })
#define SP_LI_T3(i) ({ register u32 r asm("$3"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_SH_P2V3(pexp, off, val) ({ register u32 _v asm("$3") = (u32)(val); register u32 _p asm("$2") = (u32)(pexp); __asm__ volatile("sh %0," #off "($2)" :: "r"(_v) : "memory"); })
#define SP_LH_A4D5(off) ({ register s32 r asm("$5"); __asm__ volatile("lh %0,%1($4)" : "=r"(r) : "i"(off), "r"(SP_a0)); r; })
#define SP_LH_T2_2(ch, k) ({ register s32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #ch "($2)\n\tlh $2," #k "($2)" : "=r"(r) : : "2"); r; })
#define SP_LHW0_B2D2W2(off) ({ register s32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlh %0," #off "($2)\n\tdsll32 %0,%0,0x10\n\tdsra32 %0,%0,0x10" : "=r"(r) : : "$2"); r; })
#define SP_ADDLUI_T3_2(hv, v) ({ register u32 _h asm("$2"); register u32 r asm("$3"); __asm__ volatile("" : "=r"(r) : "r"(v)); __asm__ volatile("lui %0,%1" : "=r"(_h) : "n"(hv)); __asm__ volatile("addu %0,%1,%2" : "=r"(r) : "r"(v), "r"(_h)); r; })
#define SP_LH_T2_3(ch, k) ({ register s32 r asm("$3"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #ch "($2)\n\tlh $3," #k "($2)" : "=r"(r) : : "2"); r; })
#define SP_ORIHI_T3_2(hv, i) ({ register u32 _h asm("$2"); register u32 r asm("$3"); __asm__ volatile("lui %0,%1" : "=r"(_h) : "n"(hv)); __asm__ volatile("ori %0,%1,%2" : "=r"(r) : "r"(_h), "n"(i)); r; })
#define SP_LB_T2_3(ch, k) ({ register s32 r asm("$3"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #ch "($2)\n\tlb $3," #k "($2)" : "=r"(r) : : "2"); r; })
#define SP_ADDR_T3(h, l) ({ register u32 r asm("$3"); __asm__ volatile("lui %0,%1\n\taddiu %0,%0,%2" : "=r"(r) : "n"(h), "n"(l)); r; })
#define SP_LB_T2_2(ch, k) ({ register s32 r asm("$2"); __asm__ volatile("lui $2,0x7000\n\tlw $2," #ch "($2)\n\tlb $2," #k "($2)" : "=r"(r) : : "2"); r; })
#define SP_W8_WS3B2(off, v) __asm__ volatile("dsll32 $3,%0,0x18\n\tdsra32 $3,$3,0x18\n\tlui $2,0x7000\n\tsw $3," #off "($2)" :: "r"(v) : "$2", "$3")
#define SP_SLLI_T3(a, i) ({ register u32 r asm("$3"); __asm__ volatile("sll %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_SH0_P4(pexp, off) ({ register u32 _p asm("$4") = (u32)(pexp); __asm__ volatile("sh $0," #off "($4)" : : : "memory"); })
#define SP_LW_B3D3(off) ({ register u32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #off "($3)" : "=r"(r)); r; })
#define SP_LB_T3_4(ch, k) ({ register s32 r asm("$4"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tlb $4," #k "($3)" : "=r"(r) : : "3"); r; })
#define SP_SW0_R3(off) __asm__ volatile("lui $3,0x7000\n\tsw $0," #off "($3)" : : : "$3")
#define SP_LB_T3_3(ch, k) ({ register s32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tlb $3," #k "($3)" : "=r"(r) : : "3"); r; })
#define SP_W8_WS4B3(off, v) __asm__ volatile("dsll32 $4,%0,0x18\n\tdsra32 $4,$4,0x18\n\tlui $3,0x7000\n\tsw $4," #off "($3)" :: "r"(v) : "$3", "$4")
#define SP_LI_T4(i) ({ register u32 r asm("$4"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_LH_T3_3(ch, k) ({ register s32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlw $3," #ch "($3)\n\tlh $3," #k "($3)" : "=r"(r) : : "3"); r; })
#define SP_ANDII_T4(a, i) ({ register u32 r asm("$4"); __asm__ volatile("andi %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_LHW0_B3D3W3(off) ({ register s32 r asm("$3"); __asm__ volatile("lui $3,0x7000\n\tlh %0," #off "($3)\n\tdsll32 %0,%0,0x10\n\tdsra32 %0,%0,0x10" : "=r"(r) : : "$3"); r; })
#define SP_LW_B3D4(off) ({ register u32 r asm("$4"); __asm__ volatile("lui $3,0x7000\n\tlw $4," #off "($3)" : "=r"(r)); r; })
#define SP_SLLI_T4(a, i) ({ register u32 r asm("$4"); __asm__ volatile("sll %0,%1,%2" : "=r"(r) : "r"(a), "n"(i)); r; })
#define SP_ADDU2_T4(a, b) ({ register u32 r asm("$4"); __asm__ volatile("addu %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
#define SP_LI_T6(i) ({ register u32 r asm("$6"); __asm__ volatile("addiu %0,$0,%1" : "=r"(r) : "n"(i)); r; })
#define SP_SH_P5V6(pexp, off, val) ({ register u32 _v asm("$6") = (u32)(val); register u32 _p asm("$5") = (u32)(pexp); __asm__ volatile("sh %0," #off "($5)" :: "r"(_v) : "memory"); })
#define SP_SH0_P5(pexp, off) ({ register u32 _p asm("$5") = (u32)(pexp); __asm__ volatile("sh $0," #off "($5)" : : : "memory"); })
#define SP_MVDADDU_T4(v) ({ register u32 r asm("$4"); __asm__ volatile("daddu %0,%1,$0" : "=r"(r) : "r"(v)); r; })

void func_005A1840(void)
{
    register u32 SP_a0 asm("$4");
    register u32 SP_a2 asm("$6");
    register u32 SP_a1 asm("$5");
    register u32 SP_r3 asm("$3");
    register u32 SP_r2 asm("$2");
    u32 SP_rv1;
    u32 SP_rv2;
    u32 SP_rv3;
    u32 SP_rv4;
    u32 SP_rv5;
    u32 SP_rv6;
    u32 SP_rv7;
    u32 SP_rv8;
    u32 SP_rv9;
    u32 SP_rv10;
    u32 SP_rv11;
    u32 SP_rv12;
    u32 SP_rv13;
    u32 SP_rv14;
    u32 SP_rv15;
    u32 SP_rv16;
    u32 SP_rv17;
    u32 SP_rv18;
    u32 SP_rv19;
    u32 SP_rv20;
    __asm__ volatile("#SPRA 0x0");
    __asm__ volatile("#SQORIG K=16;P=29:-16,31:0;E=29:16,31:0");
    SP_SW0_R2(0x1124);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1124)));
    SP_SW_R2(0x1128, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1114)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LH_A3D4(0x156)));
    SP_W16TO(SP_a0, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_a0, 65535)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LHW0_B2D4W4(0x1110)));
    if ((s32)(SP_a0) < 0) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDLUI_T4_3(184, SP_a0)));
        SP_SW_R2(0x1110, SP_a0);
    }
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1110)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LB_A3D4(0xEC)));
    SP_SB_R2(0x1124, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1114)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LH_A4D3(0x158)));
    SP_W16TO(SP_a0, SP_r3);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_a0, 65535)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LHW0_B2D3W4(0x1110)));
    if ((s32)(SP_a0) < 0) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDLUI_T4_3(184, SP_a0)));
        SP_SW_R2(0x1110, SP_a0);
    }
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1110)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LB_A3D4(0xEC)));
    SP_SB_R2(0x1128, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LB_B2D4(0x1128)));
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LB_B2D2(0x1128)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDU2_T3(SP_a0, SP_r2)));
    SP_SB_R2(0x1128, SP_r3);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LB_B2D4(0x1124)));
    __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_LB_B2D6(0x1128)));
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_ADDU2_T5(SP_a0, SP_a2)));
    SP_SB_R2(0x1124, SP_a1);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LBU_B2D4(0x1124)));
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_SLLI_T5(SP_a0, 3)));
    SP_SB_R2(0x1124, SP_a1);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDR_T4(0x6A, 1962)));
    SP_SW_R2(0x1104, SP_a0);
    __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_LW_B2D6(0x1104)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LHW0_B2D5W4(0x1124)));
    __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_ADDU2_T6(SP_a2, SP_a0)));
    SP_SW_R2(0x1104, SP_a2);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LW_B2D5(0x1118)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_a1, 374)));
    SP_SW_R2(0x1110, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1104)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 2)));
    SP_SW_R2(0x1104, SP_a0);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LH_A3D2(0x0)));
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LW_B3D5(0x1110)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_a1, 2)));
    SP_SW_R3(0x1110, SP_a0);
    SP_SH_P5V2((SP_a1), 0x0, SP_r2);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1104)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r2, 2)));
    SP_SW_R3(0x1104, SP_a0);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LH_A2D5(0x0)));
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1110)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r2, 2)));
    SP_SW_R3(0x1110, SP_a0);
    SP_SH_P2V5((SP_r2), 0x0, SP_a1);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LI_T5(176)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1110, SP_r3);
    SP_SH_P4V5((SP_a0), 0x0, SP_a1);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(224)));
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1110)));
    SP_SH_P2V3((SP_r2), 0x0, SP_r3);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1118)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 382)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1104)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1104, SP_r3);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LH_A4D5(0x0)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1110, SP_r3);
    SP_SH_P4V5((SP_a0), 0x0, SP_a1);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1104)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1104, SP_r3);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LH_A4D5(0x0)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1110, SP_r3);
    SP_SH_P4V5((SP_a0), 0x0, SP_a1);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LI_T5(192)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1110, SP_r3);
    SP_SH_P4V5((SP_a0), 0x0, SP_a1);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(224)));
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1110)));
    SP_SH_P2V3((SP_r2), 0x0, SP_r3);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LH_T2_2(0x1114, 0x156)));
    SP_W16TO(SP_r2, SP_r2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 65535)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D2W2(0x1110)));
    if ((s32)(SP_r2) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1110)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDLUI_T3_2(184, SP_r3)));
        SP_SW_R2(0x1110, SP_r3);
    }
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LH_T2_3(0x1110, 0x11E)));
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1118)));
    SP_SH_P2V3((SP_r2), 0x28, SP_r3);
    SP_rv1 = func_005A2FE0(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ORIHI_T3_2(186, 50016)));
    SP_SW_R2(0x1100, SP_r3);
    SP_rv2 = func_005A2390(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LB_T2_3(0x1110, 0x102)));
    SP_SB_R2(0x1124, SP_r3);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1118)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 118)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDR_T3(0x6A, 1994)));
    SP_SW_R2(0x1100, SP_r3);
    SP_SW0_R2(0x1158);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LB_T2_2(0x1118, 0x2C)));
    SP_W8_WS3B2(0x1150, SP_r2);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
    if ((s32)(SP_r2) >= 0) {
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
        if (SP_r2) {
            __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1100)));
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 16)));
            SP_SW_R2(0x1100, SP_r3);
        }
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1100)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 16)));
        SP_SW_R2(0x1100, SP_r3);
    }
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(7)));
    SP_SW_R2(0x1144, SP_r3);
    SP_rv3 = func_005A1360(SP_a0, SP_a1, SP_a2);
    SP_SW0_R2(0x1158);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LB_T2_2(0x1118, 0x2C)));
    SP_W8_WS3B2(0x1150, SP_r2);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
    if ((s32)(SP_r2) >= 0) {
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
        if (SP_r2) {
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDR_T3(0x6A, 1722)));
            SP_SW_R2(0x110C, SP_r3);
            goto SP_fe1;
        }
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDR_T3(0x6A, 1762)));
        SP_SW_R2(0x110C, SP_r3);
        __asm__ volatile("" : : : "memory");
        goto SP_fe1;
    } else {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDR_T3(0x6A, 1802)));
        SP_SW_R2(0x110C, SP_r3);
        SP_fe1: ;
    }
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1118)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 358)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(3)));
    SP_SW_R2(0x1144, SP_r3);
    SP_rv4 = func_005A13D0(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1118)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 294)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(15)));
    SP_SW_R2(0x1144, SP_r3);
    SP_rv5 = func_005A13D0(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LH_T2_2(0x1114, 0x156)));
    SP_W16TO(SP_r2, SP_r2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 65535)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D2W2(0x1110)));
    if ((s32)(SP_r2) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1110)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDLUI_T3_2(184, SP_r3)));
        SP_SW_R2(0x1110, SP_r3);
    }
    SP_SW0_R2(0x1124);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDR_T3(0x6A, 2090)));
    SP_SW_R2(0x1104, SP_r3);
    SP_SW0_R2(0x1158);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LB_T2_3(0x1110, 0x123)));
    SP_SB_R2(0x1124, SP_r3);
    SP_W8TO(SP_r3, SP_r3);
    SP_SW_R2(0x1150, SP_r3);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
    if ((s32)(SP_r2) >= 0) {
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1124)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 1)));
        SP_SW_R2(0x1124, SP_r3);
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1124)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_SLLI_T3(SP_r2, 4)));
        SP_SW_R2(0x1124, SP_r3);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1104)));
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1124)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDU2_T3(SP_r3, SP_r2)));
        SP_SW_R2(0x1104, SP_r3);
    }
    SP_SW0_R2(0x1158);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LB_T2_2(0x1114, 0x89)));
    SP_W8_WS3B2(0x1150, SP_r2);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1150)));
    if (SP_r2) {
        __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1104)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 96)));
        SP_SW_R2(0x1104, SP_r3);
    }
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1118)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 86)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(7)));
    SP_SW_R2(0x1144, SP_r3);
    SP_rv6 = func_005A1440(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1118)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 358)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LI_T5(32)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1110, SP_r3);
    SP_SH_P4V5((SP_a0), 0x0, SP_a1);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1110, SP_r3);
    SP_SH0_P4(SP_a0, 0x0);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LI_T5(160)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1110, SP_r3);
    SP_SH_P4V5((SP_a0), 0x0, SP_a1);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LI_T5(216)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1110)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_a0, 2)));
    SP_SW_R2(0x1110, SP_r3);
    SP_SH_P4V5((SP_a0), 0x0, SP_a1);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1118)));
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDIUI_T3(SP_r2, 150)));
    SP_SW_R2(0x1110, SP_r3);
    SP_rv7 = func_005A0C00(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LI_T3(27)));
    SP_SH_R2(0x1128, SP_r3);
    SP_rv8 = func_005A0E40(SP_a0, SP_a1, SP_a2);
    SP_rv9 = func_005A0D80(SP_a0, SP_a1, SP_a2);
    SP_SW0_R2(0x1128);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LH_T2_3(0x1118, 0x28)));
    SP_SH_R2(0x1128, SP_r3);
    SP_rv10 = func_005A0F20(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LH_T2_2(0x1114, 0x158)));
    SP_W16TO(SP_r2, SP_r2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ANDII_T3(SP_r2, 65535)));
    SP_SW_R2(0x1110, SP_r3);
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LHW0_B2D2W2(0x1110)));
    if ((s32)(SP_r2) < 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B2D3(0x1110)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ADDLUI_T3_2(184, SP_r3)));
        SP_SW_R2(0x1110, SP_r3);
    }
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LH_T2_3(0x1110, 0x11E)));
    __asm__ volatile("" : "=r"(SP_r2) : "0"(SP_LW_B2D2(0x1118)));
    SP_SH_P2V3((SP_r2), 0x2A, SP_r3);
    SP_rv11 = func_005A2FE0(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_ORIHI_T3_2(186, 50048)));
    SP_SW_R2(0x1100, SP_r3);
    SP_rv12 = func_005A2390(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LB_T3_4(0x1110, 0x102)));
    SP_SB_R3(0x1124, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1118)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 134)));
    SP_SW_R3(0x1110, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDR_T4(0x6A, 2042)));
    SP_SW_R3(0x1100, SP_a0);
    SP_SW0_R3(0x1158);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LB_T3_3(0x1118, 0x2C)));
    SP_W8_WS4B3(0x1150, SP_r3);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1150)));
    if ((s32)(SP_r3) >= 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1150)));
        if (SP_r3) {
            __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1100)));
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 16)));
            SP_SW_R3(0x1100, SP_a0);
        }
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1100)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 16)));
        SP_SW_R3(0x1100, SP_a0);
    }
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(7)));
    SP_SW_R3(0x1144, SP_a0);
    SP_rv13 = func_005A1360(SP_a0, SP_a1, SP_a2);
    SP_SW0_R3(0x1158);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LB_T3_3(0x1118, 0x2C)));
    SP_W8_WS4B3(0x1150, SP_r3);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1150)));
    if ((s32)(SP_r3) >= 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1150)));
        if (SP_r3) {
            __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDR_T4(0x6A, 1842)));
            SP_SW_R3(0x110C, SP_a0);
            goto SP_fe2;
        }
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDR_T4(0x6A, 1882)));
        SP_SW_R3(0x110C, SP_a0);
        __asm__ volatile("" : : : "memory");
        goto SP_fe2;
    } else {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDR_T4(0x6A, 1922)));
        SP_SW_R3(0x110C, SP_a0);
        SP_fe2: ;
    }
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1118)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 366)));
    SP_SW_R3(0x1110, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(3)));
    SP_SW_R3(0x1144, SP_a0);
    SP_rv14 = func_005A13D0(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1118)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 326)));
    SP_SW_R3(0x1110, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(15)));
    SP_SW_R3(0x1144, SP_a0);
    SP_rv15 = func_005A13D0(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LH_T3_3(0x1114, 0x158)));
    SP_W16TO(SP_r3, SP_r3);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ANDII_T4(SP_r3, 65535)));
    SP_SW_R3(0x1110, SP_a0);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LHW0_B3D3W3(0x1110)));
    if ((s32)(SP_r3) < 0) {
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1110)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDLUI_T4_3(184, SP_a0)));
        SP_SW_R3(0x1110, SP_a0);
    }
    SP_SW0_R3(0x1124);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDR_T4(0x6A, 2282)));
    SP_SW_R3(0x1104, SP_a0);
    SP_SW0_R3(0x1158);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LB_T3_4(0x1110, 0x123)));
    SP_SB_R3(0x1124, SP_a0);
    SP_W8TO(SP_a0, SP_a0);
    SP_SW_R3(0x1150, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1150)));
    if ((s32)(SP_a0) >= 0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1124)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 1)));
        SP_SW_R3(0x1124, SP_a0);
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1124)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_SLLI_T4(SP_r3, 4)));
        SP_SW_R3(0x1124, SP_a0);
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1104)));
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1124)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDU2_T4(SP_a0, SP_r3)));
        SP_SW_R3(0x1104, SP_a0);
    }
    SP_SW0_R3(0x1158);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LB_T3_3(0x1114, 0x89)));
    SP_W8_WS4B3(0x1150, SP_r3);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B3D4(0x1150)));
    if (SP_a0) {
        __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1104)));
        __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 96)));
        SP_SW_R3(0x1104, SP_a0);
    }
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1118)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 102)));
    SP_SW_R3(0x1110, SP_a0);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LI_T4(7)));
    SP_SW_R3(0x1144, SP_a0);
    SP_rv16 = func_005A1440(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1118)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 366)));
    SP_SW_R3(0x1110, SP_a0);
    __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_LI_T6(32)));
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LW_B3D5(0x1110)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_a1, 2)));
    SP_SW_R3(0x1110, SP_a0);
    SP_SH_P5V6((SP_a1), 0x0, SP_a2);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LW_B3D5(0x1110)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_a1, 2)));
    SP_SW_R3(0x1110, SP_a0);
    SP_SH0_P5(SP_a1, 0x0);
    __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_LI_T6(208)));
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LW_B3D5(0x1110)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_a1, 2)));
    SP_SW_R3(0x1110, SP_a0);
    SP_SH_P5V6((SP_a1), 0x0, SP_a2);
    __asm__ volatile("" : "=r"(SP_a2) : "0"(SP_LI_T6(216)));
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LW_B3D5(0x1110)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_a1, 2)));
    SP_SW_R3(0x1110, SP_a0);
    SP_SH_P5V6((SP_a1), 0x0, SP_a2);
    __asm__ volatile("" : "=r"(SP_r3) : "0"(SP_LW_B3D3(0x1118)));
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_ADDIUI_T4(SP_r3, 222)));
    SP_SW_R3(0x1110, SP_a0);
    SP_rv17 = func_005A0CC0(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LI_T5(60)));
    SP_SH_R3(0x1128, SP_a1);
    SP_rv18 = func_005A0E40(SP_a0, SP_a1, SP_a2);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_MVDADDU_T4(SP_rv18)));
    SP_rv19 = func_005A0D80(SP_a0, SP_a1, SP_a2);
    SP_SW0_R2(0x1128);
    __asm__ volatile("" : "=r"(SP_a0) : "0"(SP_LW_B2D4(0x1118)));
    __asm__ volatile("" : "=r"(SP_a1) : "0"(SP_LH_A4D5(0x2A)));
    SP_SH_R2(0x1128, SP_a1);
    SP_rv20 = func_005A0F20(SP_a0, SP_a1, SP_a2);
}
