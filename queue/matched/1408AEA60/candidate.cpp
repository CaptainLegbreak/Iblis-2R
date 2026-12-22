// Reserve-like helper for a registry container.

struct Vector_1405A2EB0 { char pad[0x18]; };
struct Record_1408C5840
{
    char pad[0x250];
    Record_1408C5840(const Record_1408C5840& other);   // 0x00000001408C5840
};
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Vector_1408B7D40 { char pad[0x18]; };
struct Entry_1408B7D40 { char pad[0x250]; };

namespace {

struct Elem_1408AEA60
{
    char pad[0x250];
};

struct Vec_1408AEA60
{
    Elem_1408AEA60* pBegin;             // +0x00
    Elem_1408AEA60* pEnd;               // +0x08
    Elem_1408AEA60* pCap;               // +0x10
};

struct Mgr_1408AEA60
{
    char pad0[0x20];
    Vector_1405A2EB0 tLock;             // +0x20
    Vec_1408AEA60 tVec;                 // +0x38
};

struct AllocVtbl_1408AEA60
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_1408AEA60
{
    AllocVtbl_1408AEA60* pVtbl;         // +0x00
};

} // namespace

void* sub_00000001408B9660(void* pSource);   // 0x00000001408B9660
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long count);   // 0x00000001405A2EB0
void* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_00000001408B7D40(Vector_1408B7D40* pVector, Entry_1408B7D40* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001408B7D40

// 0x00000001408AEA60
void sub_00000001408AEA60(void* pSource)
{
    Mgr_1408AEA60* pMgr = reinterpret_cast<Mgr_1408AEA60*>(sub_00000001408B9660(pSource));
    sub_00000001405A2EB0(&pMgr->tLock, 0x400);
    Vec_1408AEA60* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408AEA60));
    if (static_cast<unsigned long long>(nCap) >= 0x400)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408AEA60));
    AllocObj_1408AEA60* pAlloc = reinterpret_cast<AllocObj_1408AEA60*>(sub_00000001406DC3E0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_1408AEA60* pNew = reinterpret_cast<Elem_1408AEA60*>(pAllocFn(pAlloc, 0x400 * sizeof(Elem_1408AEA60), 8));
    Elem_1408AEA60* pEnd = pVec->pEnd;
    Elem_1408AEA60* pSrc = pVec->pBegin;
    Elem_1408AEA60* pDst = pNew;
    while (pSrc != pEnd)
    {
        __assume(pDst != 0);
        new (pDst) Record_1408C5840(*reinterpret_cast<const Record_1408C5840*>(pSrc));
        ++pDst;
        ++pSrc;
    }
    sub_00000001408B7D40(reinterpret_cast<Vector_1408B7D40*>(pVec), reinterpret_cast<Entry_1408B7D40*>(pNew), static_cast<unsigned long long>(nCount), 0x400);
}
