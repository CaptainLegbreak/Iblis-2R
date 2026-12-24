#include <new>

struct Member_140CAF870
{
    void* aData[0x78 / 8];

    Member_140CAF870(const Member_140CAF870& other);   // 0x0000000140CAF870
};
typedef unsigned long long size_t;
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B03D0[];   // 0x00000001416B03D0

struct OptionalInt_140CB0930
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04
};

struct Callable_140CB0930
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    void* pOwner;                           // 0x10
    bool bFirst;                            // 0x18
    bool bSecond;                           // 0x19
    char unk0x1A[0x1C - 0x1A];
    OptionalInt_140CB0930 tOptional;        // 0x1C
    char unk0x24[0x28 - 0x24];
    Member_140CAF870 tMember;               // 0x28
    bool bThird;                            // 0xA0
    char unk0xA1[0xB0 - 0xA1];
    unsigned long long nTail;               // 0xB0
};

__forceinline void CopyOptional_140CB0930(OptionalInt_140CB0930* pTo, const OptionalInt_140CB0930* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        pTo->nValue = pFrom->nValue;
}

// Copies the callable into pWhere: two pointers, two flags, an optional value, the member, a flag and a tail value.
// 0x0000000140CB0930
Callable_140CB0930* sub_0000000140CB0930(const Callable_140CB0930* pThis, Callable_140CB0930* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    pWhere->pOwner = pThis->pOwner;
    pWhere->bFirst = pThis->bFirst;
    pWhere->bSecond = pThis->bSecond;
    CopyOptional_140CB0930(&pWhere->tOptional, &pThis->tOptional);
    new (&pWhere->tMember) Member_140CAF870(pThis->tMember);
    pWhere->bThird = pThis->bThird;
    pWhere->nTail = pThis->nTail;
    pWhere->pVtbl = g_00000001416B03D0;
    return pWhere;
}
