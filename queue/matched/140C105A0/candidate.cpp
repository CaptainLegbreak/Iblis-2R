struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178C838[];   // 0x000000014178C838

struct Bound_140C105A0
{
    Payload_1413832F0 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    unsigned long long aText[5];            // 0x28  string: data 0x00, length 0x08
};
struct Event140C105A0
{
    void** pVTable;                         // 0x00
    Bound_140C105A0 tBound;                     // 0x08
};

__forceinline void CopyBound_140C105A0(Bound_140C105A0* pTo, const Bound_140C105A0* pFrom)
{
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
}

// Copies the callable into pWhere: the payload through its copy helper and the text, then sets the final vtable.
// 0x0000000140C105A0
Event140C105A0* sub_0000000140C105A0(const Event140C105A0* pThis, Event140C105A0* pWhere)
{
    const Bound_140C105A0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C105A0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_000000014178C838;
    return pWhere;
}
