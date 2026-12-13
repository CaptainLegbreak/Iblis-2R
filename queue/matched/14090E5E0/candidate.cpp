struct Payload_1402A5F60
{
    void* aData[0xB8 / 8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175C778[];   // 0x000000014175C778

struct Bound_14090E5E0
{
    Payload_1402A5F60 tPayload0;            // 0x00
    int nB8;                                // 0xB8
    bool bBC;                               // 0xBC
};
struct Event14090E5E0
{
    void** pVTable;                         // 0x00
    Bound_14090E5E0 tBound;                     // 0x08
};

__forceinline void CopyBound_14090E5E0(Bound_14090E5E0* pTo, const Bound_14090E5E0* pFrom)
{
    new (&pTo->tPayload0) Payload_1402A5F60(pFrom->tPayload0);
    pTo->nB8 = pFrom->nB8;
    pTo->bBC = pFrom->bBC;
}

// Copies the callable into pWhere: the payload through its copy constructor, an int and a flag, then sets the final vtable.
// 0x000000014090E5E0
Event14090E5E0* sub_000000014090E5E0(const Event14090E5E0* pThis, Event14090E5E0* pWhere)
{
    const Bound_14090E5E0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_14090E5E0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_000000014175C778;
    return pWhere;
}
