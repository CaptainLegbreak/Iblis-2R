// Reserve-like helper for a pool container.

struct Vector_1405A2EB0 { char pad[0x18]; };
struct Vector_1405A2F60 { char pad[0x18]; };
struct sub_000000014057A290_Element { char pad[0xd0]; };
struct Pool_140580D80;

namespace {

struct Elem_140589940
{
    char pad[0xd0];
};

struct Vec_140589940
{
    Elem_140589940* pBegin;             // +0x00
    Elem_140589940* pEnd;               // +0x08
    Elem_140589940* pCap;               // +0x10
};

struct PoolLayout_140589940
{
    char pad0[0x20];
    Vector_1405A2EB0 tLock;             // +0x20
    Vec_140589940 tVec;                 // +0x38
};

struct AllocVtbl_140589940
{
    void* (*pSlot0)(void*);
    void* (*pAlloc)(void*, unsigned int nSize, int nAlign);   // +0x08
};

struct AllocObj_140589940
{
    AllocVtbl_140589940* pVtbl;         // +0x00
};

} // namespace

struct Registry_140580D80
{
    PoolLayout_140589940& Assure();     // 0x0000000140580D80
};

void sub_00000001405A2EB0(Vector_1405A2EB0* self, unsigned long long count);   // 0x00000001405A2EB0
void* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs allocator singleton is called through its local vtable view; the default allocator returns 16-byte aligned memory
void sub_00000001405C5D20(void* pDst, const void* pSrc);   // 0x00000001405C5D20
void sub_00000001405A2F60(Vector_1405A2F60* pVector, sub_000000014057A290_Element* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001405A2F60

// 0x0000000140589940
void sub_0000000140589940(void* pSource)
{
    PoolLayout_140589940* pPool = &reinterpret_cast<Registry_140580D80*>(pSource)->Assure();
    sub_00000001405A2EB0(&pPool->tLock, 0x400);
    Vec_140589940* pVec = &pPool->tVec;
    long long nCap = (reinterpret_cast<char*>(pVec->pCap) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_140589940));
    if (static_cast<unsigned long long>(nCap) >= 0x400)
        return;
    long long nCount = (reinterpret_cast<char*>(pVec->pEnd) - reinterpret_cast<char*>(pVec->pBegin)) / static_cast<long long>(sizeof(Elem_140589940));
    AllocObj_140589940* pAlloc = reinterpret_cast<AllocObj_140589940*>(sub_00000001406DC3E0());
    void* (*pAllocFn)(void*, unsigned int, int) = pAlloc->pVtbl->pAlloc;
    Elem_140589940* pNew = reinterpret_cast<Elem_140589940*>(pAllocFn(pAlloc, 0x400 * sizeof(Elem_140589940), 8));
    Elem_140589940* pEnd = pVec->pEnd;
    Elem_140589940* pSrc = pVec->pBegin;
    Elem_140589940* pDst = pNew;
    while (pSrc != pEnd)
    {
        sub_00000001405C5D20(pDst, pSrc);
        ++pDst;
        ++pSrc;
    }
    sub_00000001405A2F60(reinterpret_cast<Vector_1405A2F60*>(pVec), reinterpret_cast<sub_000000014057A290_Element*>(pNew), static_cast<unsigned long long>(nCount), 0x400);
}
