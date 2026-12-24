// Reserve-like helper for a registry container.

struct Vector_140534580 { char pad[0x18]; };
struct sub_00000001400F2880
{
    char pad[0x250];
    sub_00000001400F2880(const sub_00000001400F2880& other);   // 0x00000001400F2880
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Vector_140846710 { char pad[0x18]; };
struct Element_140846710 { char pad[0x250]; };

namespace {

struct Elem_14083DAA0
{
    char pad[0xB8];
};

struct Vec_14083DAA0
{
    Elem_14083DAA0* pBegin;             // +0x00
    Elem_14083DAA0* pEnd;               // +0x08
    Elem_14083DAA0* pCap;               // +0x10
};

struct Mgr_14083DAA0
{
    char pad0[0x20];
    Vector_140534580 tLock;             // +0x20
    Vec_14083DAA0 tVec;                 // +0x38
};

struct AllocVtbl_14083DAA0
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_14083DAA0
{
    AllocVtbl_14083DAA0* pVtbl;         // +0x00
};

} // namespace

struct Pool_140849150;
struct Registry_140849150
{
    Pool_140849150& Assure();   // 0x0000000140849150
};
void sub_0000000140534580(Vector_140534580* self, unsigned long long count);   // 0x0000000140534580
void* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_0000000140846710(Vector_140846710* pVector, Element_140846710* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846710

// 0x000000014083DAA0
void sub_000000014083DAA0(Registry_140849150* pRegistry)
{
    Mgr_14083DAA0* pMgr = reinterpret_cast<Mgr_14083DAA0*>(&pRegistry->Assure());
    sub_0000000140534580(&pMgr->tLock, 0x400);
    Vec_14083DAA0* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14083DAA0));
    if (static_cast<unsigned long long>(nCap) >= 0x400)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14083DAA0));
    AllocObj_14083DAA0* pAlloc = reinterpret_cast<AllocObj_14083DAA0*>(sub_000000014066C7B0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_14083DAA0* pNew = reinterpret_cast<Elem_14083DAA0*>(pAllocFn(pAlloc, 0x400 * sizeof(Elem_14083DAA0), 8));
    Elem_14083DAA0* pEnd = pVec->pEnd;
    Elem_14083DAA0* pSrc = pVec->pBegin;
    Elem_14083DAA0* pDst = pNew;
    while (pSrc != pEnd)
    {
        __assume(pDst != 0);
        new (pDst) sub_00000001400F2880(*reinterpret_cast<const sub_00000001400F2880*>(pSrc));
        ++pDst;
        ++pSrc;
    }
    sub_0000000140846710(reinterpret_cast<Vector_140846710*>(pVec), reinterpret_cast<Element_140846710*>(pNew), static_cast<unsigned long long>(nCount), 0x400);
}
