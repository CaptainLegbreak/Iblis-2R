struct D2Object140BE52C0Strc;

typedef void (*PFN140BE52C0)(void* pContext, int n, void* p38, void* p10);

struct D2Object140BE52C0Strc
{
    void* p0;                           // 0x00
    PFN140BE52C0 pfn;                   // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x70 - 0x38];              // 0x38
    void* pContext;                     // 0x70
};

// 0x0000000140BE52C0
void sub_0000000140BE52C0(D2Object140BE52C0Strc* pObject, int* pValue)
{
    pObject->pfn(pObject->pContext, *pValue, pObject->a38, pObject->a10);
}
