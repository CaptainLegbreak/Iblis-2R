// sljit emit_cmp (sljitLir.c 8.44, BSD licence): compares src1 with src2 by a flag-setting subtract
// and returns the conditional jump; an immediate first operand is swapped to second place.

typedef int sljit_s32;
typedef long long sljit_sw;

struct Context_14126A550
{
    int nError;                         // 0x00
};

struct Jump_1412679C0;
struct Compiler_1412679C0;

int sub_0000000141267490(Context_14126A550* pContext, int nArg2, int nArg3, int nArg4, int nArg5, void* pArg6, int nArg7, unsigned long long nArg8);   // 0x0000000141267490
// iblis: differs sljit emit_op2 returns the error code, which this caller tests
Jump_1412679C0* sub_00000001412679C0(Compiler_1412679C0* pCompiler, int nType);   // 0x00000001412679C0

#define SLJIT_IMM                   0x40
#define SLJIT_UNUSED                0
#define SLJIT_I32_OP                0x100
#define SLJIT_REWRITABLE_JUMP       0x1000
#define SLJIT_SET_Z                 0x0200
#define VARIABLE_FLAG_SHIFT         10
#define SLJIT_SUB                   0x62
#define SLJIT_NOT_ZERO              1
#define SLJIT_LESS                  2
#define SLJIT_GREATER_EQUAL         3
#define SLJIT_GREATER               4
#define SLJIT_LESS_EQUAL            5
#define SLJIT_SIG_LESS              6
#define SLJIT_SIG_GREATER_EQUAL     7
#define SLJIT_SIG_GREATER           8
#define SLJIT_SIG_LESS_EQUAL        9

// 0x0000000141268050
Jump_1412679C0* sub_0000000141268050(Context_14126A550* compiler, sljit_s32 type,
    sljit_s32 src1, sljit_sw src1w,
    sljit_s32 src2, sljit_sw src2w)
{
    sljit_s32 flags, tmp_src, condition;
    sljit_sw tmp_srcw;

    if (compiler->nError)
        return 0;

    condition = type & 0xff;

    if ((src1 & SLJIT_IMM) && !(src2 & SLJIT_IMM)) {
        switch (condition) {
        case SLJIT_LESS:
            condition = SLJIT_GREATER;
            break;
        case SLJIT_GREATER_EQUAL:
            condition = SLJIT_LESS_EQUAL;
            break;
        case SLJIT_GREATER:
            condition = SLJIT_LESS;
            break;
        case SLJIT_LESS_EQUAL:
            condition = SLJIT_GREATER_EQUAL;
            break;
        case SLJIT_SIG_LESS:
            condition = SLJIT_SIG_GREATER;
            break;
        case SLJIT_SIG_GREATER_EQUAL:
            condition = SLJIT_SIG_LESS_EQUAL;
            break;
        case SLJIT_SIG_GREATER:
            condition = SLJIT_SIG_LESS;
            break;
        case SLJIT_SIG_LESS_EQUAL:
            condition = SLJIT_SIG_GREATER_EQUAL;
            break;
        }

        type = condition | (type & (SLJIT_I32_OP | SLJIT_REWRITABLE_JUMP));
        tmp_src = src1;
        src1 = src2;
        src2 = tmp_src;
        tmp_srcw = src1w;
        src1w = src2w;
        src2w = tmp_srcw;
    }

    if (condition <= SLJIT_NOT_ZERO)
        flags = SLJIT_SET_Z;
    else
        flags = condition << VARIABLE_FLAG_SHIFT;

    if (sub_0000000141267490(compiler, SLJIT_SUB | flags | (type & SLJIT_I32_OP),
            SLJIT_UNUSED, 0, src1, (void*)src1w, src2, (unsigned long long)src2w))
        return 0;
    return sub_00000001412679C0(reinterpret_cast<Compiler_1412679C0*>(compiler), condition | (type & (SLJIT_REWRITABLE_JUMP | SLJIT_I32_OP)));
}
