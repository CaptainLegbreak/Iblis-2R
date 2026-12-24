// Reserve-like helper for a registry container.

struct Vector_140534580 { char pad[0x18]; };
struct Record_140854340
{
    char pad[0x250];
    Record_140854340(const Record_140854340& other);   // 0x0000000140854340
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Vector_140846840 { char pad[0x18]; };
struct Entry_140846840 { char pad[0x250]; };

namespace {

struct Elem_14083D660
{
    char pad[0x250];
};

struct Vec_14083D660
{
    Elem_14083D660* pBegin;             // +0x00
    Elem_14083D660* pEnd;               // +0x08
    Elem_14083D660* pCap;               // +0x10
};

struct Mgr_14083D660
{
    char pad0[0x20];
    Vector_140534580 tLock;             // +0x20
    Vec_14083D660 tVec;                 // +0x38
};

struct AllocVtbl_14083D660
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_14083D660
{
    AllocVtbl_14083D660* pVtbl;         // +0x00
};

} // namespace

struct Pool_140848160;
struct Registry_140848160
{
    Pool_140848160& Assure();   // 0x0000000140848160
};
void sub_0000000140534580(Vector_140534580* self,unsigned long long count);   // 0x0000000140534580
void* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_0000000140846840(Vector_140846840* pVector, Entry_140846840* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846840

// 0x000000014083D660
void sub_000000014083D660(void* pSource)
{
    Mgr_14083D660* pMgr = reinterpret_cast<Mgr_14083D660*>((&((Registry_140848160*)pSource)->Assure()));
    sub_0000000140534580(&pMgr->tLock, 0x400);
    Vec_14083D660* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14083D660));
    if (static_cast<unsigned long long>(nCap) >= 0x400)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14083D660));
    AllocObj_14083D660* pAlloc = reinterpret_cast<AllocObj_14083D660*>(sub_000000014066C7B0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_14083D660* pNew = reinterpret_cast<Elem_14083D660*>(pAllocFn(pAlloc, 0x400 * sizeof(Elem_14083D660), 8));
    Elem_14083D660* pEnd = pVec->pEnd;
    Elem_14083D660* pSrc = pVec->pBegin;
    Elem_14083D660* pDst = pNew;
    while (pSrc != pEnd)
    {
        __assume(pDst != 0);
        new (pDst) Record_140854340(*reinterpret_cast<const Record_140854340*>(pSrc));
        ++pDst;
        ++pSrc;
    }
    sub_0000000140846840(reinterpret_cast<Vector_140846840*>(pVec), reinterpret_cast<Entry_140846840*>(pNew), static_cast<unsigned long long>(nCount), 0x400);
}
