// Reserve-like helper for a registry container.

struct Vector_1405A2EB0 { char pad[0x18]; };
struct Object_1408C5A50
{
    char pad[0x1E8];
    Object_1408C5A50(const Object_1408C5A50& other);   // 0x00000001408C5A50
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Vector_1408B77B0 { char pad[0x18]; };
struct Owner_1405A2080 { char pad[0x1E8]; };

namespace {

struct Elem_1408B0070
{
    char pad[0x1E8];
};

struct Vec_1408B0070
{
    Elem_1408B0070* pBegin;             // +0x00
    Elem_1408B0070* pEnd;               // +0x08
    Elem_1408B0070* pCap;               // +0x10
};

struct Mgr_1408B0070
{
    char pad0[0x20];
    Vector_1405A2EB0 tLock;             // +0x20
    Vec_1408B0070 tVec;                 // +0x38
};

struct AllocVtbl_1408B0070
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_1408B0070
{
    AllocVtbl_1408B0070* pVtbl;         // +0x00
};

} // namespace

struct Pool_1405A88B0;
struct Registry_1405A88B0
{
    Pool_1405A88B0& Assure();   // 0x00000001405A88B0
};
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long count);   // 0x00000001405A2EB0
void* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_00000001408B77B0(Vector_1408B77B0* pVector, Owner_1405A2080* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B77B0

// 0x00000001408B0070
void sub_00000001408B0070(Registry_1405A88B0* pRegistry)
{
    Mgr_1408B0070* pMgr = reinterpret_cast<Mgr_1408B0070*>(&pRegistry->Assure());
    sub_00000001405A2EB0(&pMgr->tLock, 2);
    Vec_1408B0070* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408B0070));
    if (static_cast<unsigned long long>(nCap) >= 2)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408B0070));
    AllocObj_1408B0070* pAlloc = reinterpret_cast<AllocObj_1408B0070*>(sub_00000001406DC3E0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_1408B0070* pNew = reinterpret_cast<Elem_1408B0070*>(pAllocFn(pAlloc, 2 * sizeof(Elem_1408B0070), 8));
    Elem_1408B0070* pEnd = pVec->pEnd;
    Elem_1408B0070* pSrc = pVec->pBegin;
    Elem_1408B0070* pDst = pNew;
    while (pSrc != pEnd)
    {
        __assume(pDst != 0);
        new (pDst) Object_1408C5A50(*reinterpret_cast<const Object_1408C5A50*>(pSrc));
        ++pDst;
        ++pSrc;
    }
    sub_00000001408B77B0(reinterpret_cast<Vector_1408B77B0*>(pVec), reinterpret_cast<Owner_1405A2080*>(pNew), static_cast<unsigned long long>(nCount), 2);
}
