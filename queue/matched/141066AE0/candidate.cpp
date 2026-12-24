struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416CFEF0[];   // 0x00000001416CFEF0

struct Bound_141066AE0
{
    unsigned long long nId;                 // 0x00
    unsigned long long nKey;                // 0x08
    Payload_1410B91F0 tHead;                // 0x10
    char unk0x20[0x38 - 0x20];
    int nValue;                             // 0x38
    char unk0x3C[0x40 - 0x3C];
    Payload_140BB2AB0 tFirst;               // 0x40
    char unk0x50[0x68 - 0x50];
    Payload_140BB2AB0 tSecond;              // 0x68
    char unk0x78[0x90 - 0x78];
    void* pTail;                            // 0x90
};
struct Event141066AE0
{
    void** pVTable;                         // 0x00
    Bound_141066AE0 tBound;                 // 0x08
};

__forceinline void CopyBound_141066AE0(Bound_141066AE0* pTo, const Bound_141066AE0* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->nKey = pFrom->nKey;
    new (&pTo->tHead) Payload_1410B91F0(pFrom->tHead);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tFirst) Payload_140BB2AB0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140BB2AB0(pFrom->tSecond);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the id, key, head payload, value, two payloads and a pointer, then sets the final vtable.
// 0x0000000141066AE0
Event141066AE0* sub_0000000141066AE0(Event141066AE0* pEvent, const Bound_141066AE0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_141066AE0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416CFEF0;
    return pEvent;
}
