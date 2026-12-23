struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BFC18[];   // 0x00000001417BFC18

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_1411229A0
{
    Payload_1413832F0 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    unsigned long long aText[5];            // 0x28  string: data 0x28, length 0x30
    Value_1410F4EE0 tValue;                 // 0x50
    void* pTail;                            // 0x70
};
struct Callable_1411229A0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1411229A0 tBound;                 // 0x10
};

__forceinline void CopyBound_1411229A0(Bound_1411229A0* pTo, const Bound_1411229A0* pFrom)
{
    new (&pTo->tHead) Payload_1413832F0(pFrom->tHead);
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    Value_1410F4EE0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then the bound head, text, held value and tail.
// 0x00000001411229A0
Callable_1411229A0* sub_00000001411229A0(const Callable_1411229A0* pThis, Callable_1411229A0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1411229A0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BFC18;
    return pWhere;
}
