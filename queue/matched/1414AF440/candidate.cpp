typedef unsigned long long size_t;
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
#pragma function(memset)   // memset is a real call here: this library is built without the memset intrinsic

void sub_00000001414B7770(void* pPart);   // 0x00000001414B7770
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001414B7750(void* pPart);   // 0x00000001414B7750
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001414B7760(void* pPart);   // 0x00000001414B7760

struct State_1414AF440
{
    char _pad00[0x04];
    unsigned int nPattern;          // 0x04
    char _pad08[0x04];
    char tFirst[0x10];              // 0x0C
    char tSecond[0x0C];             // 0x1C
    char tThird[0x50];              // 0x28
};

// 0x00000001414AF440
void sub_00000001414AF440(State_1414AF440* pState)
{
    memset(pState, 0, 0x78);
    pState->nPattern = 0x80808080;
    sub_00000001414B7770(pState->tFirst);
    sub_00000001414B7750(pState->tSecond);
    sub_00000001414B7760(pState->tThird);
}
