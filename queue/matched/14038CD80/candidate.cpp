extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct D2UnknownInnerStrc
{
    char unk0x00[0x40];
    void* p48;                              // 0x48
};

struct D2Unit14038CD80Strc
{
    int nType;                              // 0x00
    char unk0x04[0x10 - 0x04];
    D2UnknownInnerStrc* pInner;             // 0x10
};

// 0x000000014038CD80
void sub_000000014038CD80(void* pUnused, D2Unit14038CD80Strc* pUnit)
{
    if (pUnit && pUnit->nType == 1 && pUnit->pInner)
        memset(&pUnit->pInner->p48, 0, sizeof(pUnit->pInner->p48));
}
