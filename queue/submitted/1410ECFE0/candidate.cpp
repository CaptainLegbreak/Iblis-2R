typedef void (*PFN1410ECFE0)(void* pContext, void* p38, void* p10);

struct D2Object1410ECFE0Strc
{
    void* p0;                           // 0x00
    PFN1410ECFE0 pfn;                   // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x98 - 0x38];              // 0x38
    void* pContext;                     // 0x98
};

// 0x00000001410ECFE0
void sub_00000001410ECFE0(D2Object1410ECFE0Strc* pObject)
{
    pObject->pfn(pObject->pContext, pObject->a38, pObject->a10);
}
