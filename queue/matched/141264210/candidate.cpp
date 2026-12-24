// sljit's x86-64 emit_do_imm32: emits [REX] opcode imm32 into the compiler's buffer.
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

// 0x0000000141264210
int sub_0000000141264210(Compiler_141263C50* pCompiler, unsigned char nRex, unsigned char nOpcode, long long nImm)
{
    unsigned long long nLength = (nRex ? 2 : 1) + sizeof(int);
    unsigned char* pInst = sub_00000001412635A0(pCompiler, 1 + nLength);
    if (!pInst)
        return pCompiler->nError;
    *pInst++ = (unsigned char)((nRex ? 2 : 1) + sizeof(int));
    pCompiler->nSize += nLength;
    if (nRex)
        *pInst++ = nRex;
    *pInst++ = nOpcode;
    *(int*)pInst = (int)nImm;
    return 0;
}
