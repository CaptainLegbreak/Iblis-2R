struct Member_141133000
{
    void* aData[0x70 / 8];

    Member_141133000(const Member_141133000& other);   // 0x0000000141133000
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0060[];   // 0x00000001416D0060

struct Bound_141068BE0
{
    Member_141133000 tMember0;              // 0x00
    void* p70;                              // 0x70
};
struct Event141068BE0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141068BE0 tBound;                     // 0x10
};

__forceinline void CopyBound_141068BE0(Bound_141068BE0* pTo, const Bound_141068BE0* pFrom)
{
    new (&pTo->tMember0) Member_141133000(pFrom->tMember0);
    pTo->p70 = pFrom->p70;
}

// Copies the callable into pWhere: the id, the member through its copy constructor and a value, then sets the final vtable.
// 0x0000000141068BE0
Event141068BE0* sub_0000000141068BE0(const Event141068BE0* pThis, Event141068BE0* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    CopyBound_141068BE0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416D0060;
    return pWhere;
}
