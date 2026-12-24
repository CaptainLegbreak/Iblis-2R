extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D2718[];   // 0x00000001416D2718

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014006E5A0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006E5A0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_00000001410F1350; // 0x00000001410F1350
struct Value_141070BA0
{
    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};
struct Message_00000001410F1350
{
    void MergeFrom(const Message_00000001410F1350& from); // 0x00000001410F1350
};


__forceinline void CopyValue_14109E050(Value_141070BA0* pTo, const Value_141070BA0* pFrom)
{
    pTo->pVtable = g_00000001416DE3E8;
    pTo->pData = nullptr;
    pTo->nSize = 0;
    pTo->nCapacity = 0;
    memset(&pTo->nFlags, 0, sizeof(pTo->nFlags));
    reinterpret_cast<Message_00000001410F1350*>(pTo)->MergeFrom(*reinterpret_cast<const Message_00000001410F1350*>(pFrom));
}

struct Bound_14109E050
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    unsigned long long aFirstText[5];       // 0x28  string: data 0x28, length 0x30
    Value_141070BA0 tFirst;                 // 0x50
    unsigned long long aSecondText[5];      // 0x70  string: data 0x70, length 0x78
    Value_141070BA0 tSecond;                // 0x98
    void* pExtra;                           // 0xB8
};

struct Callable_14109E050
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14109E050 tBound;                 // 0x10
};

__forceinline void CopyBound_14109E050(Bound_14109E050* pTo, const Bound_14109E050* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0(pCount, &pFrom->nValue);
    sub_000000014005CDB0(pTo->aFirstText, (const void*)pFrom->aFirstText[0], pFrom->aFirstText[1]);
    CopyValue_14109E050(&pTo->tFirst, &pFrom->tFirst);
    sub_000000014005CDB0(pTo->aSecondText, (const void*)pFrom->aSecondText[0], pFrom->aSecondText[1]);
    CopyValue_14109E050(&pTo->tSecond, &pFrom->tSecond);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, two texts with their tracked values, and the
// pointer.
// 0x000000014109E050
Callable_14109E050* sub_000000014109E050(const Callable_14109E050* pThis, Callable_14109E050* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_14109E050(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D2718;
    return pWhere;
}
