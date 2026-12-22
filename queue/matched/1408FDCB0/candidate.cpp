using U64 = unsigned long long;
using I64 = long long;

struct Allocator;
struct AllocatorTable { void (*slot0)(); void* (*allocate)(Allocator*, U64, U64); };
struct Allocator { const AllocatorTable* table; };
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1408FDCB0 { U64 aWords[26]; };

// Array of 0xD0-byte elements. The top bit of nCapacity marks storage the array does not own.
struct Array_1408FDCB0 {
    Element_1408FDCB0* pData;
    I64 nSize;
    U64 nCapacity;
};

// Takes over the other array's storage when it owns it; otherwise copies its elements into this array.
// 0x00000001408FDCB0
void sub_00000001408FDCB0(Array_1408FDCB0* self, Array_1408FDCB0* other)
{
    if ((I64)other->nCapacity >= 0) {
        Element_1408FDCB0* pData = other->pData;
        self->nCapacity &= 0x7FFFFFFFFFFFFFFFull;
        self->pData = pData;
        self->nSize = other->nSize;
        self->nCapacity = other->nCapacity & 0x7FFFFFFFFFFFFFFFull;
        other->pData = nullptr;
        other->nSize = 0;
        other->nCapacity &= 0x8000000000000000ull;
        return;
    }
    self->nSize = 0;
    struct { Element_1408FDCB0* v; } pSrcHeld;   // non-original: a one-member struct decides the register
    pSrcHeld.v = other->pData;
    struct { Element_1408FDCB0* v; } pEndHeld;   // non-original: a one-member struct decides the register
    pEndHeld.v = pSrcHeld.v + other->nSize;
    I64 nCount = pEndHeld.v - pSrcHeld.v;
    if ((U64)nCount > (self->nCapacity & 0x7FFFFFFFFFFFFFFFull) || (I64)self->nCapacity >= 0) {
        Allocator* pAllocator = ((Allocator*)sub_0000000140BB4BD0());
        void* (*pfnAllocate)(Allocator*, U64, U64) = pAllocator->table->allocate;
        self->pData = (Element_1408FDCB0*)pfnAllocate(pAllocator, nCount * sizeof(Element_1408FDCB0), 0x10);
        self->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
    }
    Element_1408FDCB0* pDst = self->pData;
    for (; pSrcHeld.v != pEndHeld.v; ++pSrcHeld.v, ++pDst)
        *pDst = *pSrcHeld.v;
    self->nSize = nCount;
}
