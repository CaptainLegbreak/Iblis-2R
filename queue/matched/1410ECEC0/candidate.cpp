struct Member_1411B76C0
{
    void* aData[0x70 / 8];

    Member_1411B76C0(const Member_1411B76C0& other);   // 0x00000001411B76C0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD5E0[];   // 0x00000001417BD5E0

struct Bound_1410ECEC0
{
    Member_1411B76C0 tMember0;              // 0x00
    void* p70;                              // 0x70
};
struct Event1410ECEC0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410ECEC0 tBound;                     // 0x10
};

__forceinline void CopyBound_1410ECEC0(Bound_1410ECEC0* pTo, const Bound_1410ECEC0* pFrom)
{
    new (&pTo->tMember0) Member_1411B76C0(pFrom->tMember0);
    pTo->p70 = pFrom->p70;
}

// Copies the callable into pWhere: the id, the member through its copy constructor and a value, then sets the final vtable.
// 0x00000001410ECEC0
Event1410ECEC0* sub_00000001410ECEC0(const Event1410ECEC0* pThis, Event1410ECEC0* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    pWhere->nId = pThis->nId;
    CopyBound_1410ECEC0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BD5E0;
    return pWhere;
}
