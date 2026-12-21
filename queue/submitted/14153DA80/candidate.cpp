typedef unsigned long long size_t;
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
#pragma function(memset)   // memset is a real call here: this library is built without the memset intrinsic

void sub_0000000141545DB0(void* pPart);   // 0x0000000141545DB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000141545D90(void* pPart);   // 0x0000000141545D90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000141545DA0(void* pPart);   // 0x0000000141545DA0

struct State_14153DA80
{
    char _pad00[0x04];
    unsigned int nPattern;          // 0x04
    char _pad08[0x04];
    char tFirst[0x10];              // 0x0C
    char tSecond[0x0C];             // 0x1C
    char tThird[0x50];              // 0x28
};

// 0x000000014153DA80
void sub_000000014153DA80(State_14153DA80* pState)
{
    memset(pState, 0, 0x78);
    pState->nPattern = 0x80808080;
    sub_0000000141545DB0(pState->tFirst);
    sub_0000000141545D90(pState->tSecond);
    sub_0000000141545DA0(pState->tThird);
}
