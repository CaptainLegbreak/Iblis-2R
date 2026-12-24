// Reserve-like helper for a registry container.

struct Vector_140534580 { char pad[0x18]; };
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Vector_140846C60 { char pad[0x18]; };
struct Element_140846C60 { char pad[0x290]; };

struct List_1408540B0;
void sub_00000001408540B0(void* pAllocator, List_1408540B0* pThis, const List_1408540B0* pOther);   // 0x00000001408540B0

namespace {

struct Elem_14083E320
{
    char pad[0x290];
    // the callee never reads its first argument
    Elem_14083E320(const Elem_14083E320& tOther) { sub_00000001408540B0(0, (List_1408540B0*)this, (const List_1408540B0*)&tOther); }
};

struct Vec_14083E320
{
    Elem_14083E320* pBegin;             // +0x00
    Elem_14083E320* pEnd;               // +0x08
    Elem_14083E320* pCap;               // +0x10
};

struct Mgr_14083E320
{
    char pad0[0x20];
    Vector_140534580 tLock;             // +0x20
    Vec_14083E320 tVec;                 // +0x38
};

struct AllocVtbl_14083E320
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_14083E320
{
    AllocVtbl_14083E320* pVtbl;         // +0x00
};

} // namespace

struct Pool_140537A00;
struct Registry_140537A00
{
    Pool_140537A00& Assure();   // 0x0000000140537A00
};
void sub_0000000140534580(Vector_140534580* self, unsigned long long count);   // 0x0000000140534580
void* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_0000000140846C60(Vector_140846C60* pVector, Element_140846C60* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846C60

struct Entry_140548600;
void sub_0000000140548600(Entry_140548600* pFirst, Entry_140548600* pLast);   // 0x0000000140548600

// 0x000000014083E320
void sub_000000014083E320(void* pSource)
{
    Mgr_14083E320* pMgr = reinterpret_cast<Mgr_14083E320*>(&static_cast<Registry_140537A00*>(pSource)->Assure());
    sub_0000000140534580(&pMgr->tLock, 0x100);
    Vec_14083E320* pVec = &pMgr->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14083E320));
    if (static_cast<unsigned long long>(nCap) >= 0x100)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_14083E320));
    AllocObj_14083E320* pAlloc = reinterpret_cast<AllocObj_14083E320*>(sub_000000014066C7B0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_14083E320* pNew = reinterpret_cast<Elem_14083E320*>(pAllocFn(pAlloc, 0x100 * sizeof(Elem_14083E320), 8));
    Elem_14083E320* pEnd = pVec->pEnd;
    Elem_14083E320* pSrc = pVec->pBegin;
    Elem_14083E320* pDst = pNew;
    while (pSrc != pEnd)
    {
        __assume(pDst != 0);
        new (pDst) Elem_14083E320(*pSrc);
        ++pDst;
        ++pSrc;
    }
    sub_0000000140548600(reinterpret_cast<Entry_140548600*>(pDst), reinterpret_cast<Entry_140548600*>(pDst));   // the empty rest of the new block
    sub_0000000140846C60(reinterpret_cast<Vector_140846C60*>(pVec), reinterpret_cast<Element_140846C60*>(pNew), static_cast<unsigned long long>(nCount), 0x100);
}
