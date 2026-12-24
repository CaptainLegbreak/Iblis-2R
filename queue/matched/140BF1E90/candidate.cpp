typedef void (*PFN140BF1E90)(void* pContext, void* p40, void* p18, int n);

struct D2Object140BF1E90Strc
{
    void* p0;                           // 0x00
    PFN140BF1E90 pfn;                   // 0x08
    char pad0x10[0x18 - 0x10];
    char a18[0x40 - 0x18];              // 0x18
    char a40[0x68 - 0x40];              // 0x40
    void* pContext;                     // 0x68
};

// 0x0000000140BF1E90
void sub_0000000140BF1E90(D2Object140BF1E90Strc* pObject, int* pValue)
{
    pObject->pfn(pObject->pContext, pObject->a40, pObject->a18, *pValue);
}
