// Ported by tools/clone_port.py from the verified 0x0000000140C440B0 (sub_0000000140C440B0): the same code once relocations are masked.
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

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
extern void* g_000000014178FFE8[];   // 0x000000014178FFE8

struct Bound_140C440B0
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    Payload_1413832F0 tPayload;             // 0x28
};
struct Event140C440B0
{
    void** pVTable;                         // 0x00
    Bound_140C440B0 tBound;                     // 0x08
};

__forceinline void CopyBound_140C440B0(Bound_140C440B0* pTo, const Bound_140C440B0* pFrom)
{
    sub_000000014005CDA0(pTo->aText, (const void*)pFrom->aText[0], pFrom->aText[1]);
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
}

// Copies the callable into pWhere: the text and the payload through its copy helper, then sets the final vtable.
// 0x0000000140C56CC0
Event140C440B0* sub_0000000140C56CC0(const Event140C440B0* pThis, Event140C440B0* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C440B0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_000000014178FFE8;
    return pWhere;
}
