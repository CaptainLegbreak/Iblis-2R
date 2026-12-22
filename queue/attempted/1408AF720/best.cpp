// Reserve-like helper for a container.

struct Vector_1405A2EB0 { char pad[0x18]; };
struct String_1408C55B0 { char pad[0x290]; };
struct StringView_1408C55B0;

namespace {

struct Elem_1408AF720
{
    char pad[0x290];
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
    AllocVtbl_1408AF720* pVtbl;          // +0x00
};

} // namespace

void* sub_00000001405A6330(void* pSource);   // 0x00000001405A6330
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long count);   // 0x00000001405A2EB0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs element copy helper called as (dst, src) on the local element view
String_1408C55B0* sub_00000001408C55B0(String_1408C55B0* pDst, const StringView_1408C55B0* pSrc);   // 0x00000001408C55B0
void sub_00000001408B8160(Vec_1408AF720* pVec, Elem_1408AF720* pNew, unsigned long long nCount, unsigned long long nCapacity);   // 0x00000001408B8160

// 0x00000001408AF720
void sub_00000001408AF720(void* pSource)
{
    Mgr_1408AF720* pMgr = reinterpret_cast<Mgr_1408AF720*>(sub_00000001405A6330(pSource));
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
        sub_00000001408C55B0(reinterpret_cast<String_1408C55B0*>(pDst), reinterpret_cast<const StringView_1408C55B0*>(pSrc));
        ++pDst;
        ++pSrc;
    }
    sub_00000001408B8160(pVec, pNew, static_cast<unsigned long long>(nCount), 0x100);
}
