// Reserve-like helper for a registry container.

struct Vector_1405A2EB0 { char pad[0x18]; };
struct sub_0000000140111C30
{
    char pad[0x250];
    sub_0000000140111C30(const sub_0000000140111C30& other);   // 0x0000000140111C30
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Vector_1408B7C10 { char pad[0x18]; };
struct Element_1408B7C10 { char pad[0x250]; };

namespace {

struct Elem_1408AEEA0
{
    char pad[0xB8];
};

struct Vec_1408AEEA0
{
    Elem_1408AEEA0* pBegin;             // +0x00
    Elem_1408AEEA0* pEnd;               // +0x08
    Elem_1408AEEA0* pCap;               // +0x10
};

struct Mgr_1408AEEA0
{
    char pad0[0x20];
    Vector_1405A2EB0 tLock;             // +0x20
    Vec_1408AEEA0 tVec;                 // +0x38
};

struct AllocVtbl_1408AEEA0
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_1408AEEA0
{
    AllocVtbl_1408AEEA0* pVtbl;         // +0x00
};

} // namespace

struct Pool_1408BA650;
struct Registry_1408BA650
{
    Pool_1408BA650& Assure();   // 0x00000001408BA650
};
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long count);   // 0x00000001405A2EB0
void* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_00000001408B7C10(Vector_1408B7C10* pVector, Element_1408B7C10* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B7C10

// 0x00000001408AEEA0
void sub_00000001408AEEA0(Registry_1408BA650* pRegistry)
{
    Mgr_1408AEEA0* pMgr = reinterpret_cast<Mgr_1408AEEA0*>(&pRegistry->Assure());
    sub_00000001405A2EB0(&pMgr->tLock, 0x400);
    Vec_1408AEEA0* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408AEEA0));
    if (static_cast<unsigned long long>(nCap) >= 0x400)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408AEEA0));
    AllocObj_1408AEEA0* pAlloc = reinterpret_cast<AllocObj_1408AEEA0*>(sub_00000001406DC3E0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_1408AEEA0* pNew = reinterpret_cast<Elem_1408AEEA0*>(pAllocFn(pAlloc, 0x400 * sizeof(Elem_1408AEEA0), 8));
    Elem_1408AEEA0* pEnd = pVec->pEnd;
    Elem_1408AEEA0* pSrc = pVec->pBegin;
    Elem_1408AEEA0* pDst = pNew;
    while (pSrc != pEnd)
    {
        __assume(pDst != 0);
        new (pDst) sub_0000000140111C30(*reinterpret_cast<const sub_0000000140111C30*>(pSrc));
        ++pDst;
        ++pSrc;
    }
    sub_00000001408B7C10(reinterpret_cast<Vector_1408B7C10*>(pVec), reinterpret_cast<Element_1408B7C10*>(pNew), static_cast<unsigned long long>(nCount), 0x400);
}
