void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
struct Member_14011AB00
{
    char aData[0x10];

    Member_14011AB00(const Member_14011AB00& other);   // 0x000000014011AB00
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417119A0[];   // 0x00000001417119A0

struct Bound_1412DDC80
{
    unsigned long long nId;                 // 0x00
    char bFlag;                             // 0x08
    char unk0x09[7];
    Payload_1412F4B00 tPayload;             // 0x10
    char unk0x20[0x38 - 0x20];
    unsigned long long aText[5];            // 0x38  string: data 0x38, length 0x40
    Member_14011AB00 tMember;               // 0x60
};
struct Event1412DDC80
{
    void** pVTable;                         // 0x00
    Bound_1412DDC80 tBound;                 // 0x08
};

__forceinline void CopyBound_1412DDC80(Bound_1412DDC80* pTo, const Bound_1412DDC80* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->bFlag = pFrom->bFlag;
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
    sub_000000014005CDB0(pTo->aText, (const void*)pFrom->aText[0], pFrom->aText[1]);
    new (&pTo->tMember) Member_14011AB00(pFrom->tMember);
}

// Constructor from the bound values: copies the id, flag, payload, text and member, then sets the final vtable.
// 0x00000001412DDC80
Event1412DDC80* sub_00000001412DDC80(Event1412DDC80* pEvent, const Bound_1412DDC80* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_1412DDC80(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417119A0;
    return pEvent;
}
