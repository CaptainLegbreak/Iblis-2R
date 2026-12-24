struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D26A8[];   // 0x00000001416D26A8

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_14109E270
{
    Payload_1412F4B00 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    unsigned long long aText[5];            // 0x28  string: data 0x28, length 0x30
    Value_141070BA0 tValue;                 // 0x50
    void* pTail;                            // 0x70
};
struct Callable_14109E270
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14109E270 tBound;                 // 0x10
};

__forceinline void CopyBound_14109E270(Bound_14109E270* pTo, const Bound_14109E270* pFrom)
{
    new (&pTo->tHead) Payload_1412F4B00(pFrom->tHead);
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    Value_141070BA0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then the bound head, text, held value and tail.
// 0x000000014109E270
Callable_14109E270* sub_000000014109E270(const Callable_14109E270* pThis, Callable_14109E270* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_14109E270(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D26A8;
    return pWhere;
}
