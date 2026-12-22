extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct D2UnknownInnerStrc
{
    char unk0x00[0x48];
    void* p48;                              // 0x48
};

struct D2Unit1403E5320Strc
{
    int nType;                              // 0x00
    char unk0x04[0x10 - 0x04];
    D2UnknownInnerStrc* pInner;             // 0x10
};

// 0x00000001403E5320
void sub_00000001403E5320(void* pUnused, D2Unit1403E5320Strc* pUnit)
{
    if (pUnit && pUnit->nType == 1 && pUnit->pInner)
        memset(&pUnit->pInner->p48, 0, sizeof(pUnit->pInner->p48));
}
