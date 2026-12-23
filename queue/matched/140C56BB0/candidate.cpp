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
extern void* g_0000000141790018[];   // 0x0000000141790018

struct Bound_140C56BB0
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    Payload_1413832F0 tPayload;             // 0x28
};
struct Event140C56BB0
{
    void** pVTable;                         // 0x00
    Bound_140C56BB0 tBound;                     // 0x08
};

__forceinline void CopyBound_140C56BB0(Bound_140C56BB0* pTo, const Bound_140C56BB0* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
}

// Copies the callable into pWhere: the text and the payload through its copy helper, then sets the final vtable.
// 0x0000000140C56BB0
Event140C56BB0* sub_0000000140C56BB0(const Event140C56BB0* pThis, Event140C56BB0* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C56BB0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_0000000141790018;
    return pWhere;
}
