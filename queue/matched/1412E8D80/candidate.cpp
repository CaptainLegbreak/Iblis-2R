// sljit's x86-64 emit_x86_instruction (sljitNativeX86_64.c as bundled with PCRE 8.38-8.44, before freg_map; BSD licence): computes the
// size of an instruction with a register/immediate operand a and a general operand b, reserves it in the compiler's
// buffer (ensure_buf, 0x1412E8080), writes the prefixes, REX byte, mod/rm, SIB, displacement and immediate, and
// returns where the caller writes the opcode. Written as sljit has it, macros expanded. Not original form: sljit is C,
// and its `!` (an int there) is written `(int)!` so the C++ front end keeps the same shape.

typedef int sljit_si;
typedef long long sljit_sw;
typedef unsigned char sljit_ub;
typedef signed char sljit_sb;

struct Compiler_1412E8730
{
    int nError;                             // 0x00
    char pad04[0x68 - 0x04];
    unsigned long long nSize;               // 0x68
    char pad70[0x80 - 0x70];
    int nMode32;                            // 0x80
};

struct Pool_1412E8080;
void* sub_00000001412E8080(Pool_1412E8080* pPool, unsigned long long nSize);   // 0x00000001412E8080
int sub_00000001412E8730(Compiler_1412E8730* pCompiler, int nReg, long long nImm);   // 0x00000001412E8730


#define SLJIT_UNUSED        0
#define SLJIT_NUMBER_OF_REGISTERS 13
#define SLJIT_SP            (SLJIT_NUMBER_OF_REGISTERS + 1)
#define TMP_REG2            (SLJIT_NUMBER_OF_REGISTERS + 3)
#define SLJIT_MEM           0x80
#define SLJIT_IMM           0x40
#define REG_MASK            0x3f
#define OFFS_REG(reg)       (((reg) >> 8) & REG_MASK)
#define OFFS_REG_MASK       (REG_MASK << 8)
#define TO_OFFS_REG(reg)    ((reg) << 8)

 /* sljit's Win64 register maps (sljitNativeX86_64.c / sljitNativeX86_common.c) */
static const sljit_ub reg_map[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 10, 11, 12, 5, 13, 14, 15, 7, 6, 3, 4, 8, 9
};
static const sljit_ub reg_lmap[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 2, 3, 4, 5, 5, 6, 7, 7, 6, 3, 4, 0, 1
};

#define REX_W               0x48
#define REX_R               0x44
#define REX_X               0x42
#define REX_B               0x41
#define REX                 0x40
#define HALFWORD_MAX        0x7fffffffll
#define HALFWORD_MIN        -0x80000000ll
#define NOT_HALFWORD(x)     ((x) > HALFWORD_MAX || (x) < HALFWORD_MIN)

#define EX86_BIN_INS        0x0010
#define EX86_SHIFT_INS      0x0020
#define EX86_REX            0x0040
#define EX86_NO_REXW        0x0080
#define EX86_BYTE_ARG       0x0100
#define EX86_HALF_ARG       0x0200
#define EX86_PREF_66        0x0400
#define EX86_PREF_F2        0x0800
#define EX86_PREF_F3        0x1000
#define EX86_SSE2_OP1       0x2000
#define EX86_SSE2_OP2       0x4000

#define GROUP_BINARY_81     0x81
#define GROUP_BINARY_83     0x83
#define GROUP_SHIFT_1       0xd1
#define GROUP_SHIFT_N       0xc1
#define GROUP_SHIFT_CL      0xd3
#define MOD_REG             0xc0

#define INC_SIZE(s)         (*inst++ = (s), compiler->nSize += (s))
#define PTR_FAIL_IF(expr)   do { if (expr) return nullptr; } while (0)

// 0x00000001412E8D80
sljit_ub* sub_00000001412E8D80(Compiler_1412E8730* compiler, sljit_si size,
    /* The register or immediate operand. */
    sljit_si a, sljit_sw imma,
    /* The general operand (not immediate). */
    sljit_si b, sljit_sw immb)
{
    sljit_ub *inst;
    sljit_ub *buf_ptr;
    sljit_ub rex = 0;
    sljit_si flags = size & ~0xf;
    sljit_si inst_size;

    size &= 0xf;
    inst_size = size;

    if (!compiler->nMode32 && !(flags & EX86_NO_REXW))
        rex |= REX_W;
    else if (flags & EX86_REX)
        rex |= REX;

    if (flags & (EX86_PREF_F2 | EX86_PREF_F3))
        inst_size++;
    if (flags & EX86_PREF_66)
        inst_size++;

    /* Calculate size of b. */
    inst_size += 1; /* mod r/m byte. */
    if (b & SLJIT_MEM) {
        if (!(b & OFFS_REG_MASK)) {
            if (NOT_HALFWORD(immb)) {
                if (sub_00000001412E8730(compiler, TMP_REG2, immb))
                    return nullptr;
                immb = 0;
                if (b & REG_MASK)
                    b |= TO_OFFS_REG(TMP_REG2);
                else
                    b |= TMP_REG2;
            }
            else if (reg_lmap[b & REG_MASK] == 4)
                b |= TO_OFFS_REG(SLJIT_SP);
        }

        if ((b & REG_MASK) == SLJIT_UNUSED)
            inst_size += 1 + sizeof(sljit_si); /* SIB byte required to avoid RIP based addressing. */
        else {
            if (reg_map[b & REG_MASK] >= 8)
                rex |= REX_B;

            if (immb != 0 && (!(b & OFFS_REG_MASK) || (b & OFFS_REG_MASK) == TO_OFFS_REG(SLJIT_SP))) {
                /* Immediate operand. */
                if (immb <= 127 && immb >= -128)
                    inst_size += sizeof(sljit_sb);
                else
                    inst_size += sizeof(sljit_si);
            }
            else if (reg_lmap[b & REG_MASK] == 5)
                inst_size += sizeof(sljit_sb);

            if ((b & OFFS_REG_MASK) != SLJIT_UNUSED) {
                inst_size += 1; /* SIB byte. */
                if (reg_map[OFFS_REG(b)] >= 8)
                    rex |= REX_X;
            }
        }
    }
    else if (!(flags & EX86_SSE2_OP2) && reg_map[b] >= 8)
        rex |= REX_B;

    if (a & SLJIT_IMM) {
        if (flags & EX86_BIN_INS) {
            if (imma <= 127 && imma >= -128) {
                inst_size += 1;
                flags |= EX86_BYTE_ARG;
            } else
                inst_size += 4;
        }
        else if (flags & EX86_SHIFT_INS) {
            imma &= compiler->nMode32 ? 0x1f : 0x3f;
            if (imma != 1) {
                inst_size ++;
                flags |= EX86_BYTE_ARG;
            }
        } else if (flags & EX86_BYTE_ARG)
            inst_size++;
        else if (flags & EX86_HALF_ARG)
            inst_size += sizeof(short);
        else
            inst_size += sizeof(sljit_si);
    }
    else {
        /* reg_map[SLJIT_PREF_SHIFT_REG] is less than 8. */
        if (!(flags & EX86_SSE2_OP1) && reg_map[a] >= 8)
            rex |= REX_R;
    }

    if (rex)
        inst_size++;

    inst = (sljit_ub*)sub_00000001412E8080(reinterpret_cast<Pool_1412E8080*>(compiler), 1 + inst_size);
    PTR_FAIL_IF(!inst);

    /* Encoding the byte. */
    INC_SIZE(inst_size);
    if (flags & EX86_PREF_F2)
        *inst++ = 0xf2;
    if (flags & EX86_PREF_F3)
        *inst++ = 0xf3;
    if (flags & EX86_PREF_66)
        *inst++ = 0x66;
    if (rex)
        *inst++ = rex;
    buf_ptr = inst + size;

    /* Encode mod/rm byte. */
    if (!(flags & EX86_SHIFT_INS)) {
        if ((flags & EX86_BIN_INS) && (a & SLJIT_IMM))
            *inst = (flags & EX86_BYTE_ARG) ? GROUP_BINARY_83 : GROUP_BINARY_81;

        if ((a & SLJIT_IMM) || (a == 0))
            *buf_ptr = 0;
        else if (!(flags & EX86_SSE2_OP1))
            *buf_ptr = reg_lmap[a] << 3;
        else
            *buf_ptr = a << 3;
    }
    else {
        if (a & SLJIT_IMM) {
            if (imma == 1)
                *inst = GROUP_SHIFT_1;
            else
                *inst = GROUP_SHIFT_N;
        } else
            *inst = GROUP_SHIFT_CL;
        *buf_ptr = 0;
    }

    if (!(b & SLJIT_MEM))
        *buf_ptr++ |= MOD_REG + (((int)!(flags & EX86_SSE2_OP2)) ? reg_lmap[b] : b);
    else if ((b & REG_MASK) != SLJIT_UNUSED) {
        if ((b & OFFS_REG_MASK) == SLJIT_UNUSED || (b & OFFS_REG_MASK) == TO_OFFS_REG(SLJIT_SP)) {
            if (immb != 0 || reg_lmap[b & REG_MASK] == 5) {
                if (immb <= 127 && immb >= -128)
                    *buf_ptr |= 0x40;
                else
                    *buf_ptr |= 0x80;
            }

            if ((b & OFFS_REG_MASK) == SLJIT_UNUSED)
                *buf_ptr++ |= reg_lmap[b & REG_MASK];
            else {
                *buf_ptr++ |= 0x04;
                *buf_ptr++ = reg_lmap[b & REG_MASK] | (reg_lmap[OFFS_REG(b)] << 3);
            }

            if (immb != 0 || reg_lmap[b & REG_MASK] == 5) {
                if (immb <= 127 && immb >= -128)
                    *buf_ptr++ = immb; /* 8 bit displacement. */
                else {
                    *(sljit_si*)buf_ptr = immb; /* 32 bit displacement. */
                    buf_ptr += sizeof(sljit_si);
                }
            }
        }
        else {
            if (reg_lmap[b & REG_MASK] == 5)
                *buf_ptr |= 0x40;
            *buf_ptr++ |= 0x04;
            *buf_ptr++ = reg_lmap[b & REG_MASK] | (reg_lmap[OFFS_REG(b)] << 3) | (immb << 6);
            if (reg_lmap[b & REG_MASK] == 5)
                *buf_ptr++ = 0;
        }
    }
    else {
        *buf_ptr++ |= 0x04;
        *buf_ptr++ = 0x25;
        *(sljit_si*)buf_ptr = immb; /* 32 bit displacement. */
        buf_ptr += sizeof(sljit_si);
    }

    if (a & SLJIT_IMM) {
        if (flags & EX86_BYTE_ARG)
            *buf_ptr = imma;
        else if (flags & EX86_HALF_ARG)
            *(short*)buf_ptr = imma;
        else if (!(flags & EX86_SHIFT_INS))
            *(sljit_si*)buf_ptr = imma;
    }

    return ((int)!(flags & EX86_SHIFT_INS)) ? inst : (inst + 1);
}
