struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD500[];   // 0x00000001417BD500

struct Bound_1410EADB0
{
    unsigned long long nId;                 // 0x00
    unsigned long long nKey;                // 0x08
    Payload_14113D830 tHead;                // 0x10
    char unk0x20[0x38 - 0x20];
    int nValue;                             // 0x38
    char unk0x3C[0x40 - 0x3C];
    Payload_140C2D9A0 tFirst;               // 0x40
    char unk0x50[0x68 - 0x50];
    Payload_140C2D9A0 tSecond;              // 0x68
    char unk0x78[0x90 - 0x78];
    void* pTail;                            // 0x90
};
struct Event1410EADB0
{
    void** pVTable;                         // 0x00
    Bound_1410EADB0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410EADB0(Bound_1410EADB0* pTo, const Bound_1410EADB0* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->nKey = pFrom->nKey;
    new (&pTo->tHead) Payload_14113D830(pFrom->tHead);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tFirst) Payload_140C2D9A0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140C2D9A0(pFrom->tSecond);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the id, key, head payload, value, two payloads and a pointer, then sets the final vtable.
// 0x00000001410EADB0
Event1410EADB0* sub_00000001410EADB0(Event1410EADB0* pEvent, const Bound_1410EADB0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_1410EADB0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BD500;
    return pEvent;
}
