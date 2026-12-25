#include <new>

typedef unsigned long long size_t;


extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B23E0[];   // 0x00000001416B23E0

struct String_000000014005D040
{
    void* aData[2];

    String_000000014005D040(const String_000000014005D040& other);   // 0x000000014005D040
};

struct sub_0000000140CD0CD0_Callable
{
    void** volatile pVtbl;
    bool bFlag;                             // 0x08
    String_000000014005D040 tPayload;             // 0x10
    char pad20[0x18];
    void* pValue;                           // 0x38
};

// 0x0000000140CD0CD0
sub_0000000140CD0CD0_Callable* sub_0000000140CD0CD0(const sub_0000000140CD0CD0_Callable* pThis, sub_0000000140CD0CD0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    new (&pWhere->tPayload) String_000000014005D040(pThis->tPayload);
    pWhere->pValue = pThis->pValue;
    pWhere->pVtbl = g_00000001416B23E0;
    return pWhere;
}
