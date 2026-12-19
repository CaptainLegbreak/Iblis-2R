// Ported by tools/clone_port.py from the verified 0x000000014136C3E0 (sub_000000014136C3E0): the same code once relocations are masked.
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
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
extern void* g_00000001417FEC80[];   // 0x00000001417FEC80

struct Bound_14136C3E0
{
    void* p0;                               // 0x00
    unsigned long long aText8[5];           // 0x08  string: data 0x00, length 0x08
    Member_14013FF20 tMember30;             // 0x30
    Payload_1413832F0 tPayload60;           // 0x60
    char unk0x70[0x88 - 0x70];
    int nValue;                             // 0x88
};
struct Event14136C3E0
{
    void** pVTable;                         // 0x00
    Bound_14136C3E0 tBound;                 // 0x08
};

__forceinline void CopyBound_14136C3E0(Bound_14136C3E0* pTo, const Bound_14136C3E0* pFrom)
{
    pTo->p0 = pFrom->p0;
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(pTo->aText8), reinterpret_cast<const char*>((const void*)pFrom->aText8[0]), pFrom->aText8[1]);
    new (&pTo->tMember30) Member_14013FF20(pFrom->tMember30);
    new (&pTo->tPayload60) Payload_1413832F0(pFrom->tPayload60);
    pTo->nValue = pFrom->nValue;
}

// Constructor from the source: a value, the text, the member, the payload and an int, then sets the final vtable.
// 0x000000014136C7D0
Event14136C3E0* sub_000000014136C7D0(Event14136C3E0* pEvent, const Bound_14136C3E0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14136C3E0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417FEC80;
    return pEvent;
}
