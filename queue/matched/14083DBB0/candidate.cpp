// Reserve-like helper for a container.

struct Vector_140534580 { char pad[0x18]; };
struct String_1401F2B60 { char pad[0x58]; };
struct StringView_1401F2B60;

namespace {

struct Element_140846650
{
    char pad[0x58];
};

struct Vector_140846650
{
    Element_140846650* pBegin;             // +0x00
    Element_140846650* pEnd;               // +0x08
    Element_140846650* pCap;               // +0x10
};

struct Mgr_14083DBB0
{
    char pad0[0x20];
    Vector_140534580 tLock;             // +0x20
    Vector_140846650 tVec;                 // +0x38
};

struct AllocVtbl_14083DBB0
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_14083DBB0
{
    AllocVtbl_14083DBB0* pVtbl;          // +0x00
};

} // namespace

struct Pool_140849620;
struct Registry_140849620
{
    Pool_140849620& Assure();   // 0x0000000140849620
};
void sub_0000000140534580(Vector_140534580* self, unsigned long long count);   // 0x0000000140534580
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs element copy helper called as (dst, src) on the local element view
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pDst, const StringView_1401F2B60* pSrc);   // 0x00000001401F2B60
void sub_0000000140846650(Vector_140846650* pVector, Element_140846650* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846650

// 0x000000014083DBB0
void sub_000000014083DBB0(void* pSource)
{
    Mgr_14083DBB0* pMgr = reinterpret_cast<Mgr_14083DBB0*>((&((Registry_140849620*)pSource)->Assure()));
    sub_0000000140534580(&pMgr->tLock, 0x400);
    Vector_140846650* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Element_140846650));
    if (static_cast<unsigned long long>(nCap) >= 0x400)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Element_140846650));
    AllocObj_14083DBB0* pAlloc = reinterpret_cast<AllocObj_14083DBB0*>(sub_000000014066C7B0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Element_140846650* pNew = reinterpret_cast<Element_140846650*>(pAllocFn(pAlloc, 0x400 * sizeof(Element_140846650), 8));
    Element_140846650* pEnd = pVec->pEnd;
    Element_140846650* pSrc = pVec->pBegin;
    Element_140846650* pDst = pNew;
    while (pSrc != pEnd)
    {
        sub_00000001401F2B60(reinterpret_cast<String_1401F2B60*>(pDst), reinterpret_cast<const StringView_1401F2B60*>(pSrc));
        ++pDst;
        ++pSrc;
    }
    sub_0000000140846650(pVec, pNew, static_cast<unsigned long long>(nCount), 0x400);
}
