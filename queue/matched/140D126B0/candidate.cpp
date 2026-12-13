void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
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
extern void* g_000000014179C298[];   // 0x000000014179C298

struct Bound_140D126B0
{
    Payload_140C2D9A0 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    unsigned long long nValue;              // 0x28
    char unk0x30[0x50 - 0x30];
    void* pFirst;                           // 0x50
    void* pSecond;                          // 0x58
};
struct Event140D126B0
{
    void** pVTable;                         // 0x00
    Bound_140D126B0 tBound;                 // 0x08
};

__forceinline void CopyBound_140D126B0(Bound_140D126B0* pTo, const Bound_140D126B0* pFrom)
{
    new (&pTo->tHead) Payload_140C2D9A0(pFrom->tHead);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    pTo->pFirst = pFrom->pFirst;
    pTo->pSecond = pFrom->pSecond;
}

// Constructor from the bound values: copies the head, count and two pointers, then sets the final vtable.
// 0x0000000140D126B0
Event140D126B0* sub_0000000140D126B0(Event140D126B0* pEvent, const Bound_140D126B0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_140D126B0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_000000014179C298;
    return pEvent;
}
