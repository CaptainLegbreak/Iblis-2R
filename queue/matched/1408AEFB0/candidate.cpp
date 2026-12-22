// Reserve-like helper for a container.

struct Vector_1405A2EB0 { char pad[0x18]; };
struct String_140237810 { char pad[0x58]; };
struct StringView_140237810;

namespace {

struct Elem_1408AEFB0
{
    char pad[0x58];
};

struct Vec_1408AEFB0
{
    Elem_1408AEFB0* pBegin;             // +0x00
    Elem_1408AEFB0* pEnd;               // +0x08
    Elem_1408AEFB0* pCap;               // +0x10
};

struct Mgr_1408AEFB0
{
    char pad0[0x20];
    Vector_1405A2EB0 tLock;             // +0x20
    Vec_1408AEFB0 tVec;                 // +0x38
};

struct AllocVtbl_1408AEFB0
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_1408AEFB0
{
    AllocVtbl_1408AEFB0* pVtbl;          // +0x00
};

} // namespace

void* sub_00000001408BAB20(void* pSource);   // 0x00000001408BAB20
void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long count);   // 0x00000001405A2EB0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs element copy helper called as (dst, src) on the local element view
String_140237810* sub_0000000140237810(String_140237810* pDst, const StringView_140237810* pSrc);   // 0x0000000140237810
void sub_00000001408B7B50(Vec_1408AEFB0* pVec, Elem_1408AEFB0* pNew, unsigned long long nCount, unsigned long long nCapacity);   // 0x00000001408B7B50

// 0x00000001408AEFB0
void sub_00000001408AEFB0(void* pSource)
{
    Mgr_1408AEFB0* pMgr = reinterpret_cast<Mgr_1408AEFB0*>(sub_00000001408BAB20(pSource));
    sub_00000001405A2EB0(&pMgr->tLock, 0x400);
    Vec_1408AEFB0* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408AEFB0));
    if (static_cast<unsigned long long>(nCap) >= 0x400)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_1408AEFB0));
    AllocObj_1408AEFB0* pAlloc = reinterpret_cast<AllocObj_1408AEFB0*>(sub_00000001406DC3E0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_1408AEFB0* pNew = reinterpret_cast<Elem_1408AEFB0*>(pAllocFn(pAlloc, 0x400 * sizeof(Elem_1408AEFB0), 8));
    Elem_1408AEFB0* pEnd = pVec->pEnd;
    Elem_1408AEFB0* pSrc = pVec->pBegin;
    Elem_1408AEFB0* pDst = pNew;
    while (pSrc != pEnd)
    {
        sub_0000000140237810(reinterpret_cast<String_140237810*>(pDst), reinterpret_cast<const StringView_140237810*>(pSrc));
        ++pDst;
        ++pSrc;
    }
    sub_00000001408B7B50(pVec, pNew, static_cast<unsigned long long>(nCount), 0x400);
}
