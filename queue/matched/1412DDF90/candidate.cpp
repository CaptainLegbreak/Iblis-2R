// Ported by tools/clone_port.py from the verified 0x00000001412DDBA0 (sub_00000001412DDBA0): the same code once relocations are masked.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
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
extern void* g_00000001417118D0[];   // 0x00000001417118D0

struct Bound_1412DDBA0
{
    void* p0;                               // 0x00
    unsigned long long aText8[5];           // 0x08  string: data 0x00, length 0x08
    Member_14011AB00 tMember30;             // 0x30
    Payload_1412F4B00 tPayload60;           // 0x60
    char unk0x70[0x88 - 0x70];
    int nValue;                             // 0x88
};
struct Event1412DDBA0
{
    void** pVTable;                         // 0x00
    Bound_1412DDBA0 tBound;                 // 0x08
};

__forceinline void CopyBound_1412DDBA0(Bound_1412DDBA0* pTo, const Bound_1412DDBA0* pFrom)
{
    pTo->p0 = pFrom->p0;
    sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(pTo->aText8), reinterpret_cast<const char*>((const void*)pFrom->aText8[0]), pFrom->aText8[1]);
    new (&pTo->tMember30) Member_14011AB00(pFrom->tMember30);
    new (&pTo->tPayload60) Payload_1412F4B00(pFrom->tPayload60);
    pTo->nValue = pFrom->nValue;
}

// Constructor from the source: a value, the text, the member, the payload and an int, then sets the final vtable.
// 0x00000001412DDF90
Event1412DDBA0* sub_00000001412DDF90(Event1412DDBA0* pEvent, const Bound_1412DDBA0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_1412DDBA0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417118D0;
    return pEvent;
}
