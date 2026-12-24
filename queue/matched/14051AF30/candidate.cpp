// Reserve-like helper for a pool container.

struct Vector_140534580 { char pad[0x18]; };
struct Vector_140534630 { char pad[0x18]; };
struct Element_14050F580 { char pad[0xd0]; };
struct Pool_140512370;

namespace {

struct Elem_14051AF30
{
    char pad[0xd0];
};

struct Vec_14051AF30
{
    Elem_14051AF30* pBegin;             // +0x00
    Elem_14051AF30* pEnd;               // +0x08
    Elem_14051AF30* pCap;               // +0x10
};

struct PoolLayout_14051AF30
{
    char pad0[0x20];
    Vector_140534580 tLock;             // +0x20
    Vec_14051AF30 tVec;                 // +0x38
};

struct AllocVtbl_14051AF30
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_14051AF30
{
    AllocVtbl_14051AF30* pVtbl;         // +0x00
};

} // namespace

struct Registry_140512370
{
    PoolLayout_14051AF30& Assure();     // 0x0000000140512370
};

void sub_0000000140534580(Vector_140534580* self, unsigned long long count);   // 0x0000000140534580
void* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_0000000140557170(void* pDst, const void* pSrc);   // 0x0000000140557170
void sub_0000000140534630(Vector_140534630* pVector, Element_14050F580* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140534630

// 0x000000014051AF30
void sub_000000014051AF30(void* pSource)
{
    PoolLayout_14051AF30* pPool = &reinterpret_cast<Registry_140512370*>(pSource)->Assure();
    sub_0000000140534580(&pPool->tLock, 0x400);
    Vec_14051AF30* pVec = &pPool->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14051AF30));
    if (static_cast<unsigned long long>(nCap) >= 0x400)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14051AF30));
    AllocObj_14051AF30* pAlloc = reinterpret_cast<AllocObj_14051AF30*>(sub_000000014066C7B0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_14051AF30* pNew = reinterpret_cast<Elem_14051AF30*>(pAllocFn(pAlloc, 0x400 * sizeof(Elem_14051AF30), 8));
    Elem_14051AF30* pEnd = pVec->pEnd;
    Elem_14051AF30* pSrc = pVec->pBegin;
    Elem_14051AF30* pDst = pNew;
    while (pSrc != pEnd)
    {
        sub_0000000140557170(pDst, pSrc);
        ++pDst;
        ++pSrc;
    }
    sub_0000000140534630(reinterpret_cast<Vector_140534630*>(pVec), reinterpret_cast<Element_14050F580*>(pNew), static_cast<unsigned long long>(nCount), 0x400);
}
