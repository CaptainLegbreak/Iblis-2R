// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1405D8500
{
    char unk0x00[0x0C];
    long volatile nRefCount;                    // 0x0C
};

struct Ref_1405D8500
{
    Shared_1405D8500* pShared;

    Ref_1405D8500() {}
    Ref_1405D8500(const Ref_1405D8500& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    Ref_1405D8500(Ref_1405D8500&& other) noexcept : pShared(other.pShared) { other.pShared = nullptr; }
    ~Ref_1405D8500();
};

struct Pair_1405D8500
{
    float fX;
    float fY;
};

struct Quad_1405D8500
{
    float aValues[4];
};

struct Vec3_14068F160 { float x, y, z; };
struct Five_14068F160 { float a[5]; };
// A description record holding a counted reference.
struct Record_1405D8500
{
    int n00;                                    // 0x00
    Vec3_14068F160 tPair04;                     // 0x04
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    unsigned char n20;                          // 0x20
    unsigned char n21;                          // 0x21
    unsigned char n22;                          // 0x22
    unsigned char n23;                          // 0x23
    Quad_1405D8500 tQuad24;                     // 0x24
    int n34;                                    // 0x34
    Pair_1405D8500 tPair38;                     // 0x38
    int n40;                                    // 0x40
    void* p48;                                  // 0x48
    Ref_1405D8500 tRef;                         // 0x50
    int n58;                                    // 0x58

    Record_1405D8500(const Record_1405D8500& other);
    Record_1405D8500(Record_1405D8500&& other) = default;
};

// Copy constructor: copies every field and takes another reference on the shared object.
// 0x00000001405D8500
static __declspec(noinline) Record_1405D8500* sub_00000001405D8500(Record_1405D8500* pThis, const Record_1405D8500* pOther)
{
    pThis->n00 = pOther->n00;
    pThis->tPair04 = pOther->tPair04;
    pThis->p10 = pOther->p10;
    pThis->p18 = pOther->p18;
    pThis->n20 = pOther->n20;
    pThis->n21 = pOther->n21;
    pThis->n22 = pOther->n22;
    pThis->n23 = pOther->n23;
    pThis->tQuad24 = pOther->tQuad24;
    pThis->n34 = pOther->n34;
    pThis->tPair38 = pOther->tPair38;
    pThis->n40 = pOther->n40;
    pThis->p48 = pOther->p48;
    pThis->tRef.pShared = pOther->tRef.pShared;
    if (pThis->tRef.pShared)
        _InterlockedExchangeAdd(&pThis->tRef.pShared->nRefCount, 1);
    pThis->n58 = pOther->n58;
    return pThis;
}
inline Record_1405D8500::Record_1405D8500(const Record_1405D8500& other) { sub_00000001405D8500(this, &other); }

struct Record_1405D8500;
Record_1405D8500* sub_000000014068F4A0(void*, Record_1405D8500*, Record_1405D8500*, Record_1405D8500*);   // 0x000000014068F4A0
void sub_0000000140686640(long long *, long long, long long, long long);   // 0x0000000140686640
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405D8500>
{
public:
    typedef Record_1405D8500 value_type;
    allocator() {}
    Record_1405D8500* allocate(size_t n) { return static_cast<Record_1405D8500*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1405D8500), alignof(Record_1405D8500))); }
    void deallocate(Record_1405D8500* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1405D8500* std::vector<Record_1405D8500>::_Umove(Record_1405D8500* pFirst, Record_1405D8500* pLast, Record_1405D8500* pTo) { return (Record_1405D8500*)sub_000000014068F4A0(nullptr, (Record_1405D8500*)(pFirst), (Record_1405D8500*)(pLast), (Record_1405D8500*)(pTo)); }
template<> __forceinline void std::vector<Record_1405D8500>::_Umove_if_noexcept(Record_1405D8500* pFirst, Record_1405D8500* pLast, Record_1405D8500* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1405D8500>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1405D8500>::_Change_array(Record_1405D8500* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140686640((long long *)(this), (long long)(pNew), (long long)(nSize), (long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_1405D8500>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014068F160
template Record_1405D8500* std::vector<Record_1405D8500>::_Emplace_reallocate<Record_1405D8500>(Record_1405D8500* const pWhere, Record_1405D8500&& tValue);
