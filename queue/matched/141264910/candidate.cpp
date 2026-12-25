// sljit's x86 fast-return emitter  (sljitNativeX86_common.c as bundled with PCRE 8.38-8.44; BSD licence): emits a
// push of the return address source (register, memory operand or 32-bit immediate, loading a wider immediate into
// TMP_REG1 first) followed by ret. Written as sljit has it, macros expanded.

typedef int sljit_si;
typedef long long sljit_sw;
typedef unsigned char sljit_ub;

struct Compiler_141263C50
{
    int nError;                             // 0x00
    char pad04[0x68 - 0x04];
    unsigned long long nSize;               // 0x68
    char pad70[0x80 - 0x70];
    int nMode32;                            // 0x80
    int nLocalSize;                         // 0x84
};

struct Pool_1412635A0;
void* sub_00000001412635A0(Pool_1412635A0* pPool, unsigned long long nSize);   // 0x00000001412635A0
int sub_0000000141263C50(Compiler_141263C50* pCompiler, int nReg, long long nImm);   // 0x0000000141263C50
sljit_ub* emit_x86_instruction(Compiler_141263C50* compiler, sljit_si size, sljit_si a, sljit_sw imma, sljit_si b, sljit_sw immb);   // 0x00000001412642A0

#define SLJIT_NUMBER_OF_REGISTERS 13
#define SLJIT_SP            (SLJIT_NUMBER_OF_REGISTERS + 1)
#define TMP_REG1            (SLJIT_NUMBER_OF_REGISTERS + 2)
#define SLJIT_MEM           0x80
#define SLJIT_MEM1(r1)      (SLJIT_MEM | (r1))
#define SLJIT_IMM           0x40
#define REG_MASK            0x3f
#define FAST_IS_REG(reg)    ((reg) <= REG_MASK)
#define HALFWORD_MAX        0x7fffffffll
#define HALFWORD_MIN        -0x80000000ll
#define NOT_HALFWORD(x)     ((x) > HALFWORD_MAX || (x) < HALFWORD_MIN)
#define REX_B               0x41
#define GROUP_FF            0xff
#define PUSH_rm             (6 << 3)
#define PUSH_i32            0x68
#define PUSH_r              0x50
#define RET_near            0xc3
#define INC_SIZE(s)         (*inst++ = (s), compiler->nSize += (s))
#define PUSH_REG(r)         (*inst++ = (PUSH_r + (r)))
#define RET()               (*inst++ = (RET_near))
#define FAIL_IF(expr)       do { if (expr) return compiler->nError; } while (0)
#define ensure_buf(c, s)    sub_00000001412635A0(reinterpret_cast<Pool_1412635A0*>(c), (s))

/* sljit's Win64 register maps (sljitNativeX86_64.c / sljitNativeX86_common.c) */
static const sljit_ub reg_lmap[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 2, 3, 4, 5, 5, 6, 7, 7, 6, 3, 4, 0, 1
};
static const sljit_ub reg_map[SLJIT_NUMBER_OF_REGISTERS + 4] = {
    0, 0, 2, 1, 10, 11, 12, 5, 13, 14, 15, 7, 6, 3, 4, 8, 9
};

// 0x0000000141264910
sljit_si sub_0000000141264910(Compiler_141263C50* compiler, sljit_si src, sljit_sw srcw)
{
    sljit_ub *inst;

    if (compiler->nError)
        return compiler->nError;
    if (src == SLJIT_MEM1(SLJIT_SP))
        srcw += compiler->nLocalSize;

    if ((src & SLJIT_IMM) && NOT_HALFWORD(srcw)) {
        FAIL_IF(sub_0000000141263C50(compiler, TMP_REG1, srcw));
        src = TMP_REG1;
    }

    if (FAST_IS_REG(src)) {
        if (reg_map[src] < 8) {
            inst = (sljit_ub*)ensure_buf(compiler, 1 + 1 + 1);
            FAIL_IF(!inst);

            INC_SIZE(1 + 1);
            PUSH_REG(reg_lmap[src]);
        }
        else {
            inst = (sljit_ub*)ensure_buf(compiler, 1 + 2 + 1);
            FAIL_IF(!inst);

            INC_SIZE(2 + 1);
            *inst++ = REX_B;
            PUSH_REG(reg_lmap[src]);
        }
    }
    else if (src & SLJIT_MEM) {
        /* REX_W is not necessary (src is not immediate). */
        compiler->nMode32 = 1;
        inst = emit_x86_instruction(compiler, 1, 0, 0, src, srcw);
        FAIL_IF(!inst);
        *inst++ = GROUP_FF;
        *inst |= PUSH_rm;

        inst = (sljit_ub*)ensure_buf(compiler, 1 + 1);
        FAIL_IF(!inst);
        INC_SIZE(1);
    }
    else {
        /* SLJIT_IMM. */
        inst = (sljit_ub*)ensure_buf(compiler, 1 + 5 + 1);
        FAIL_IF(!inst);

        INC_SIZE(5 + 1);
        *inst++ = PUSH_i32;
        *(sljit_si*)inst = (sljit_si)srcw;
        inst += sizeof(sljit_si);
    }

    RET();
    return 0;
}
