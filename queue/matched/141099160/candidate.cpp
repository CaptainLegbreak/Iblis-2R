unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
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
extern void* g_00000001416D2030[];   // 0x00000001416D2030

struct Bound_141099160
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Payload_140BB2AB0 tPayload;             // 0x28
    char unk0x38[0x50 - 0x38];
    void* pTail;                            // 0x50
};
struct Source14111D890
{
    unsigned long long nId;                 // 0x00
    Bound_141099160 tBound;                 // 0x08
};
struct Event141099160
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141099160 tBound;                 // 0x10
};

__forceinline void CopyBound_141099160(Bound_141099160* pTo, const Bound_141099160* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    new (&pTo->tPayload) Payload_140BB2AB0(pFrom->tPayload);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound count, payload and tail pointer, then sets the final vtable.
// 0x0000000141099160
Event141099160* sub_0000000141099160(Event141099160* pEvent, const Source14111D890* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141099160(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D2030;
    return pEvent;
}
