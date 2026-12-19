// sljit's x86-64 compiler state (the error code, the code size).
// iblis: lang:c
#include <stddef.h>

typedef struct Compiler_1412E8730 Compiler_1412E8730;

struct Compiler_1412E8730
{
    int nError;                             // 0x00
    char pad04[0x68 - 0x04];
    unsigned long long nSize;               // 0x68
};

struct Pool_1412E8080;
void* sub_00000001412E8080(struct Pool_1412E8080* pPool, unsigned long long nSize);   // 0x00000001412E8080

// Emits `mov rcx, rax`, preceded by `mov r8, rcx` for ops from 0x1D on, into the compiler's buffer.
// 0x00000001412E9240
int sub_00000001412E9240(Compiler_1412E8730* pCompiler, int nOp)
{
    unsigned char* pInst = sub_00000001412E8080(pCompiler, 1 + ((nOp < 0x1D) ? 3 : 6));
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
