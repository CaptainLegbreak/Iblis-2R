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
extern void* g_00000001416CFEB8[];   // 0x00000001416CFEB8

struct Bound_141066B60
{
    Payload_1410B91F0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_1410B91F0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    int nValue;                             // 0x50
    char unk0x54[0x58 - 0x54];
    Payload_140BB2AB0 tThird;               // 0x58
    char unk0x68[0x80 - 0x68];
    Payload_140BB2AB0 tFourth;              // 0x80
    char unk0x90[0xA8 - 0x90];
    void* pTail;                            // 0xA8
};
struct Source_141066B60
{
    unsigned long long nId;                 // 0x00
    Bound_141066B60 tBound;                 // 0x08
};
struct Event141066B60
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141066B60 tBound;                 // 0x10
};

__forceinline void CopyBound_141066B60(Bound_141066B60* pTo, const Bound_141066B60* pFrom)
{
    new (&pTo->tFirst) Payload_1410B91F0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_1410B91F0(pFrom->tSecond);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tThird) Payload_140BB2AB0(pFrom->tThird);
    new (&pTo->tFourth) Payload_140BB2AB0(pFrom->tFourth);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, two payloads, a value, two more payloads and a pointer, then sets the final vtable.
// 0x0000000141066B60
Event141066B60* sub_0000000141066B60(Event141066B60* pEvent, const Source_141066B60* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141066B60(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416CFEB8;
    return pEvent;
}
