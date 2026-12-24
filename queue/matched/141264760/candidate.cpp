// sljit's x86-64 compiler state (the error code, the code size).
// iblis: lang:c
#include <stddef.h>

typedef struct Compiler_141263C50 Compiler_141263C50;

struct Compiler_141263C50
{
    int nError;                             // 0x00
    char pad04[0x68 - 0x04];
    unsigned long long nSize;               // 0x68
};

struct Pool_1412635A0;
void* sub_00000001412635A0(struct Pool_1412635A0* pPool, unsigned long long nSize);   // 0x00000001412635A0

// Emits `mov rcx, rax`, preceded by `mov r8, rcx` for ops from 0x1D on, into the compiler's buffer.
struct sljit_compiler;

// 0x0000000141264760
int sub_0000000141264760(struct sljit_compiler * compiler, int nOp)
{
    Compiler_141263C50* pCompiler = (Compiler_141263C50*)compiler;
    unsigned char* pInst = sub_00000001412635A0(pCompiler, 1 + ((nOp < 0x1D) ? 3 : 6));
    if (!pInst)
        return pCompiler->nError;
    *pInst++ = (nOp < 0x1D) ? 3 : 6;
    pCompiler->nSize += (nOp < 0x1D) ? 3 : 6;
    if (nOp >= 0x1D)
    {
        *pInst++ = 0x4C;
        *pInst++ = 0x8B;
        *pInst++ = 0xC1;
    }
    *pInst++ = 0x48;
    *pInst++ = 0x8B;
    *pInst++ = 0xC8;
    return 0;
}
