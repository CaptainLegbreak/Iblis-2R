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
extern void* g_00000001417BD498[];   // 0x00000001417BD498

struct Bound_1410EAE30
{
    Payload_14113D830 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_14113D830 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    int nValue;                             // 0x50
    char unk0x54[0x58 - 0x54];
    Payload_140C2D9A0 tThird;               // 0x58
    char unk0x68[0x80 - 0x68];
    Payload_140C2D9A0 tFourth;              // 0x80
    char unk0x90[0xA8 - 0x90];
    void* pTail;                            // 0xA8
};
struct Source_1410EAE30
{
    unsigned long long nId;                 // 0x00
    Bound_1410EAE30 tBound;                 // 0x08
};
struct Event1410EAE30
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410EAE30 tBound;                 // 0x10
};

__forceinline void CopyBound_1410EAE30(Bound_1410EAE30* pTo, const Bound_1410EAE30* pFrom)
{
    new (&pTo->tFirst) Payload_14113D830(pFrom->tFirst);
    new (&pTo->tSecond) Payload_14113D830(pFrom->tSecond);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tThird) Payload_140C2D9A0(pFrom->tThird);
    new (&pTo->tFourth) Payload_140C2D9A0(pFrom->tFourth);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, two payloads, a value, two more payloads and a pointer, then sets the final vtable.
// 0x00000001410EAE30
Event1410EAE30* sub_00000001410EAE30(Event1410EAE30* pEvent, const Source_1410EAE30* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410EAE30(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BD498;
    return pEvent;
}
