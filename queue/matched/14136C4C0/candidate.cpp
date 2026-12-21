void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
struct Member_14013FF20
{
    char aData[0x10];

    Member_14013FF20(const Member_14013FF20& other);   // 0x000000014013FF20
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FEE90[];   // 0x00000001417FEE90
// iblis: differs legacy source spelling; ABI-identical to the verified type

struct Bound_14136C4C0
{
    unsigned long long nId;                 // 0x00
    char bFlag;                             // 0x08
    char unk0x09[7];
    Payload_1413832F0 tPayload;             // 0x10
    char unk0x20[0x38 - 0x20];
    unsigned long long aText[5];            // 0x38  string: data 0x38, length 0x40
    Member_14013FF20 tMember;               // 0x60
};
struct Event14136C4C0
{
    void** pVTable;                         // 0x00
    Bound_14136C4C0 tBound;                 // 0x08
};

__forceinline void CopyBound_14136C4C0(Bound_14136C4C0* pTo, const Bound_14136C4C0* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->bFlag = pFrom->bFlag;
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
    sub_000000014005CDA0(pTo->aText, (const void*)pFrom->aText[0], pFrom->aText[1]);
    new (&pTo->tMember) Member_14013FF20(pFrom->tMember);
}

// Constructor from the bound values: copies the id, flag, payload, text and member, then sets the final vtable.
// 0x000000014136C4C0
Event14136C4C0* sub_000000014136C4C0(Event14136C4C0* pEvent, const Bound_14136C4C0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14136C4C0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417FEE90;
    return pEvent;
}
