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
extern void* g_00000001416D0E48[];   // 0x00000001416D0E48

struct Bound_14107E690
{
    Payload_140BB2AB0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_140BB2AB0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    Payload_140BB2AB0 tThird;               // 0x50
    char unk0x60[0x78 - 0x60];
    int nValue;                             // 0x78
    char unk0x7C[0x80 - 0x7C];
    Payload_140BB2AB0 tFourth;              // 0x80
};
struct Source_14107E690
{
    unsigned long long nId;                 // 0x00
    Bound_14107E690 tBound;                 // 0x08
};
struct Event14107E690
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14107E690 tBound;                 // 0x10
};

__forceinline void CopyBound_14107E690(Bound_14107E690* pTo, const Bound_14107E690* pFrom)
{
    new (&pTo->tFirst) Payload_140BB2AB0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140BB2AB0(pFrom->tSecond);
    new (&pTo->tThird) Payload_140BB2AB0(pFrom->tThird);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tFourth) Payload_140BB2AB0(pFrom->tFourth);
}

// Constructor from the source: copies the id, three payloads, a value and a fourth payload, then sets the final vtable.
// 0x000000014107E690
Event14107E690* sub_000000014107E690(Event14107E690* pEvent, const Source_14107E690* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_14107E690(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D0E48;
    return pEvent;
}
