struct D2Object140C606D0Strc;

typedef void (*PFN140C606D0)(void* pContext, int n, void* p38, void* p10);

struct D2Object140C606D0Strc
{
    void* p0;                           // 0x00
    PFN140C606D0 pfn;                   // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x70 - 0x38];              // 0x38
    void* pContext;                     // 0x70
};

// 0x0000000140C606D0
void sub_0000000140C606D0(D2Object140C606D0Strc* pObject, int* pValue)
{
    pObject->pfn(pObject->pContext, *pValue, pObject->a38, pObject->a10);
}
