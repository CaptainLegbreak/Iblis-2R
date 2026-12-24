// iblis: lang:c
#include <stddef.h>

typedef struct Block_1412635A0 Block_1412635A0;
typedef struct Block_141263620 Block_141263620;
typedef struct Jump_1412679C0 Jump_1412679C0;
typedef struct Compiler_1412679C0 Compiler_1412679C0;

struct Block_1412635A0;
struct Block_141263620;
struct Jump_1412679C0 { Jump_1412679C0* pNext; unsigned long long nUnknown08,nFlags,nUnknown18; };
struct Compiler_1412679C0 {
    int nError; char _unk04[0xC]; Jump_1412679C0* pFirstJump; char _unk18[0x10]; Jump_1412679C0* pLastJump;
    char _unk30[0x10]; Block_1412635A0* pBlocks40; Block_141263620* pBlocks48; char _unk50[0x18]; unsigned long long nSize;
};
void* sub_0000000141263620(Compiler_1412679C0*,unsigned long long); // 0x0000000141263620
// iblis: differs same compiler-state pool at +0x48, callers interpret the allocation as a jump node
unsigned char* sub_00000001412635A0(Compiler_1412679C0*,unsigned long long); // 0x00000001412635A0
// iblis: differs same compiler-state pool at +0x40
int sub_0000000141264760(Compiler_1412679C0*,int); // 0x0000000141264760
// iblis: differs same compiler state, nError+0 and nSize+0x68
// sljit's jump descriptor construction and short opcode record emission.
// 0x00000001412679C0
Jump_1412679C0* sub_00000001412679C0(Compiler_1412679C0* pCompiler,int nType) {
    if(pCompiler->nError) return NULL;
    Jump_1412679C0* pJump=(Jump_1412679C0*)sub_0000000141263620(pCompiler,0x20);
    if(!pJump) { pCompiler->nError=2; return NULL; }
    pJump->pNext=NULL;
    pJump->nFlags=nType&0x1000;
    if(pCompiler->pLastJump) pCompiler->pLastJump->pNext=pJump;
    else pCompiler->pFirstJump=pJump;
    pCompiler->pLastJump=pJump;
    nType&=0xFF;
    if(nType>=0x1B && sub_0000000141264760(pCompiler,nType)) return NULL;
    pCompiler->nSize+=(nType>=0x18 ? 0xD : 0xF);
    unsigned char* pInst=sub_00000001412635A0(pCompiler,2);
    if(!pInst) { pCompiler->nError=2; return NULL; }
    *pInst++=0;
    *pInst++=(unsigned char)nType+2;
    return pJump;
}

