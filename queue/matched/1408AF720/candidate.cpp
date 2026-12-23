// Reserve-like helper for a registry container.

struct Vector_1405A2EB0 { char pad[0x18]; };
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Vector_1408B8160 { char pad[0x18]; };
struct Element_1408B8160 { char pad[0x290]; };

struct List_1408C55B0;
void sub_00000001408C55B0(void* pAllocator, List_1408C55B0* pThis, const List_1408C55B0* pOther);   // 0x00000001408C55B0

namespace {

struct Elem_1408AF720
{
    char pad[0x290];
    // the callee never reads its first argument
    Elem_1408AF720(const Elem_1408AF720& tOther) { sub_00000001408C55B0(0, (List_1408C55B0*)this, (const List_1408C55B0*)&tOther); }
};

struct Vec_1408AF720
{
    Elem_1408AF720* pBegin;             // +0x00
    Elem_1408AF720* pEnd;               // +0x08
    Elem_1408AF720* pCap;               // +0x10
};

struct Mgr_1408AF720
{
    char pad0[0x20];
    Vector_1405A2EB0 tLock;             // +0x20
    Vec_1408AF720 tVec;                 // +0x38
};

struct AllocVtbl_1408AF720
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_1408AF720
{
    AllocVtbl_1408AF720* pVtbl;         // +0x00
};

} // namespace

struct Pool_1405A6330;
struct Registry_1405A6330
{
    Pool_1405A6330& Assure();   // 0x00000001405A6330
};
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long count);   // 0x00000001405A2EB0
void* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_00000001408B8160(Vector_1408B8160* pVector, Element_1408B8160* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B8160

struct Entry_1405B70D0;
void sub_00000001405B70D0(Entry_1405B70D0* pFirst, Entry_1405B70D0* pLast);   // 0x00000001405B70D0

// 0x00000001408AF720
void sub_00000001408AF720(void* pSource)
{
    Mgr_1408AF720* pMgr = reinterpret_cast<Mgr_1408AF720*>(&static_cast<Registry_1405A6330*>(pSource)->Assure());
    sub_00000001405A2EB0(&pMgr->tLock, 0x100);
    Vec_1408AF720* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408AF720));
    if (static_cast<unsigned long long>(nCap) >= 0x100)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408AF720));
    AllocObj_1408AF720* pAlloc = reinterpret_cast<AllocObj_1408AF720*>(sub_00000001406DC3E0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_1408AF720* pNew = reinterpret_cast<Elem_1408AF720*>(pAllocFn(pAlloc, 0x100 * sizeof(Elem_1408AF720), 8));
    Elem_1408AF720* pEnd = pVec->pEnd;
    Elem_1408AF720* pSrc = pVec->pBegin;
    Elem_1408AF720* pDst = pNew;
    while (pSrc != pEnd)
    {
        __assume(pDst != 0);
        new (pDst) Elem_1408AF720(*pSrc);
        ++pDst;
        ++pSrc;
    }
    sub_00000001405B70D0(reinterpret_cast<Entry_1405B70D0*>(pDst), reinterpret_cast<Entry_1405B70D0*>(pDst));   // the empty rest of the new block
    sub_00000001408B8160(reinterpret_cast<Vector_1408B8160*>(pVec), reinterpret_cast<Element_1408B8160*>(pNew), static_cast<unsigned long long>(nCount), 0x100);
}
