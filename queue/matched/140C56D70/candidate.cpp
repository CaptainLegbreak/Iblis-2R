struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Payload_14113D830
{
    void* aData[0x10 / 8];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178FFB8[];   // 0x000000014178FFB8

struct Bound_140C56D70
{
    unsigned long long aText0[5];           // 0x00  string: data 0x00, length 0x08
    Payload_14113D830 tPayload28;           // 0x28
};
struct Event140C56D70
{
    void** pVTable;                         // 0x00
    Bound_140C56D70 tBound;                     // 0x08
};

__forceinline void CopyBound_140C56D70(Bound_140C56D70* pTo, const Bound_140C56D70* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aText0, (const char*)((const void*)pFrom->aText0[0]), pFrom->aText0[1]);
    new (&pTo->tPayload28) Payload_14113D830(pFrom->tPayload28);
}

// Copies the callable into pWhere: the text and the payload through its copy helper, then sets the final vtable.
// 0x0000000140C56D70
Event140C56D70* sub_0000000140C56D70(const Event140C56D70* pThis, Event140C56D70* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C56D70(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_000000014178FFB8;
    return pWhere;
}
