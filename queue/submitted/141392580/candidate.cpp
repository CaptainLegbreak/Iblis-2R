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
extern void* g_00000001418025E8[];   // 0x00000001418025E8

struct Bound_141392580
{
    Payload_1413832F0 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    void* p28;                              // 0x28
    void* p30;                              // 0x30
};
struct Event141392580
{
    void** pVTable;                         // 0x00
    Bound_141392580 tBound;                     // 0x08
};

__forceinline void CopyBound_141392580(Bound_141392580* pTo, const Bound_141392580* pFrom)
{
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
    pTo->p28 = pFrom->p28;
    pTo->p30 = pFrom->p30;
}

// Copies the callable into pWhere: the payload through its copy helper and two values, then sets the final vtable.
// 0x0000000141392580
Event141392580* sub_0000000141392580(const Event141392580* pThis, Event141392580* pWhere)
{
    const Bound_141392580* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_141392580(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001418025E8;
    return pWhere;
}
