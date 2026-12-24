void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Member_14011AB00
{
    void* aData[0x30 / 8];

    Member_14011AB00(const Member_14011AB00& other);   // 0x000000014011AB00
};
struct Payload_1412F4B00
{
    void* aData[0x10 / 8];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141711930[];   // 0x0000000141711930

struct Bound_1412DDC10
{
    void* p0;                               // 0x00
    unsigned long long aText8[5];           // 0x08  string: data 0x00, length 0x08
    Member_14011AB00 tMember30;             // 0x30
    Payload_1412F4B00 tPayload60;           // 0x60
};
struct Event1412DDC10
{
    void** pVTable;                         // 0x00
    Bound_1412DDC10 tBound;                     // 0x08
};

__forceinline void CopyBound_1412DDC10(Bound_1412DDC10* pTo, const Bound_1412DDC10* pFrom)
{
    pTo->p0 = pFrom->p0;
    sub_000000014005CDB0(pTo->aText8, (const void*)pFrom->aText8[0], pFrom->aText8[1]);
    new (&pTo->tMember30) Member_14011AB00(pFrom->tMember30);
    new (&pTo->tPayload60) Payload_1412F4B00(pFrom->tPayload60);
}

// Constructor from the source: a value, the text, the member and the payload through their copy helpers, then sets the final vtable.
// 0x00000001412DDC10
Event1412DDC10* sub_00000001412DDC10(Event1412DDC10* pEvent, const Bound_1412DDC10* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_1412DDC10(&pEvent->tBound, pSource);
    pEvent->pVTable = g_0000000141711930;
    return pEvent;
}
