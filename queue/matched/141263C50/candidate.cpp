// The table is sljit's reg_map and the helper its ensure_buf.
// sljit's x86-64 emit_load_imm64: emits `mov reg, imm64` (REX.W [+B], B8+r, imm64) into the compiler's buffer.
// iblis: lang:c
#include <stddef.h>

typedef struct Compiler_141263C50 Compiler_141263C50;

struct Compiler_141263C50
{
    int nError;                             // 0x00
    char pad04[0x68 - 0x04];
    unsigned long long nSize;               // 0x68
};

extern const unsigned char g_00000001415FF6C0[];   // 0x00000001415FF6C0
struct Pool_1412635A0;
void* sub_00000001412635A0(struct Pool_1412635A0* pPool, unsigned long long nSize);   // 0x00000001412635A0

// 0x0000000141263C50
int sub_0000000141263C50(Compiler_141263C50* pCompiler, int nReg, long long nImm)
{
    unsigned char* pInst = sub_00000001412635A0(pCompiler, 1 + 2 + sizeof(long long));
    if (!pInst)
        return pCompiler->nError;
    *pInst++ = 2 + sizeof(long long);
    pCompiler->nSize += 2 + sizeof(long long);
    unsigned char nCode = g_00000001415FF6C0[nReg];
    *pInst++ = 0x48 | ((nCode <= 7) ? 0 : 0x01);
    *pInst++ = (unsigned char)(0xB8 + (nCode & 0x7));
    *(long long*)pInst = nImm;
    return 0;
}
