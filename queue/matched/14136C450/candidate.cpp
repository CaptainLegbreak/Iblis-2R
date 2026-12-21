void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Member_14013FF20
{
    void* aData[0x30 / 8];

    Member_14013FF20(const Member_14013FF20& other);   // 0x000000014013FF20
};
struct Payload_1413832F0
{
    void* aData[0x10 / 8];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FEE30[];   // 0x00000001417FEE30

struct Bound_14136C450
{
    void* p0;                               // 0x00
    unsigned long long aText8[5];           // 0x08  string: data 0x00, length 0x08
    Member_14013FF20 tMember30;             // 0x30
    Payload_1413832F0 tPayload60;           // 0x60
};
struct Event14136C450
{
    void** pVTable;                         // 0x00
    Bound_14136C450 tBound;                     // 0x08
};

__forceinline void CopyBound_14136C450(Bound_14136C450* pTo, const Bound_14136C450* pFrom)
{
    pTo->p0 = pFrom->p0;
    sub_000000014005CDA0(pTo->aText8, (const void*)pFrom->aText8[0], pFrom->aText8[1]);
    new (&pTo->tMember30) Member_14013FF20(pFrom->tMember30);
    new (&pTo->tPayload60) Payload_1413832F0(pFrom->tPayload60);
}

// Constructor from the source: a value, the text, the member and the payload through their copy helpers, then sets the final vtable.
// 0x000000014136C450
Event14136C450* sub_000000014136C450(Event14136C450* pEvent, const Bound_14136C450* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14136C450(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417FEE30;
    return pEvent;
}
