#include <new>

typedef unsigned long long size_t;


extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179F9A0[];   // 0x000000014179F9A0

struct String_000000014005D060
{
    void* aData[2];

    String_000000014005D060(const String_000000014005D060& other);   // 0x000000014005D060
};

struct sub_0000000140D54F30_Callable
{
    void** volatile pVtbl;
    bool bFlag;                             // 0x08
    String_000000014005D060 tPayload;             // 0x10
    char pad20[0x18];
    void* pValue;                           // 0x38
};

// 0x0000000140D54F30
sub_0000000140D54F30_Callable* sub_0000000140D54F30(const sub_0000000140D54F30_Callable* pThis, sub_0000000140D54F30_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    new (&pWhere->tPayload) String_000000014005D060(pThis->tPayload);
    pWhere->pValue = pThis->pValue;
    pWhere->pVtbl = g_000000014179F9A0;
    return pWhere;
}
