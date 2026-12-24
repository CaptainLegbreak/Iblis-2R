// Reserve-like helper for a registry container.

struct Vector_140534580 { char pad[0x18]; };
struct Object_140854550
{
    char pad[0x1E8];
    Object_140854550(const Object_140854550& other);   // 0x0000000140854550
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Vector_140846330 { char pad[0x18]; };
struct Owner_140533750 { char pad[0x1E8]; };

namespace {

struct Elem_14083EC70
{
    char pad[0x1E8];
};

struct Vec_14083EC70
{
    Elem_14083EC70* pBegin;             // +0x00
    Elem_14083EC70* pEnd;               // +0x08
    Elem_14083EC70* pCap;               // +0x10
};

struct Mgr_14083EC70
{
    char pad0[0x20];
    Vector_140534580 tLock;             // +0x20
    Vec_14083EC70 tVec;                 // +0x38
};

struct AllocVtbl_14083EC70
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_14083EC70
{
    AllocVtbl_14083EC70* pVtbl;         // +0x00
};

} // namespace

struct Pool_140539F80;
struct Registry_140539F80
{
    Pool_140539F80& Assure();   // 0x0000000140539F80
};
void sub_0000000140534580(Vector_140534580* self, unsigned long long count);   // 0x0000000140534580
void* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_0000000140846330(Vector_140846330* pVector, Owner_140533750* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846330

// 0x000000014083EC70
void sub_000000014083EC70(Registry_140539F80* pRegistry)
{
    Mgr_14083EC70* pMgr = reinterpret_cast<Mgr_14083EC70*>(&pRegistry->Assure());
    sub_0000000140534580(&pMgr->tLock, 2);
    Vec_14083EC70* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14083EC70));
    if (static_cast<unsigned long long>(nCap) >= 2)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14083EC70));
    AllocObj_14083EC70* pAlloc = reinterpret_cast<AllocObj_14083EC70*>(sub_000000014066C7B0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_14083EC70* pNew = reinterpret_cast<Elem_14083EC70*>(pAllocFn(pAlloc, 2 * sizeof(Elem_14083EC70), 8));
    Elem_14083EC70* pEnd = pVec->pEnd;
    Elem_14083EC70* pSrc = pVec->pBegin;
    Elem_14083EC70* pDst = pNew;
    while (pSrc != pEnd)
    {
        __assume(pDst != 0);
        new (pDst) Object_140854550(*reinterpret_cast<const Object_140854550*>(pSrc));
        ++pDst;
        ++pSrc;
    }
    sub_0000000140846330(reinterpret_cast<Vector_140846330*>(pVec), reinterpret_cast<Owner_140533750*>(pNew), static_cast<unsigned long long>(nCount), 2);
}
