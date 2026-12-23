// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140647EB0
{
    char unk0x00[0x0C];
    long volatile nRefCount;                    // 0x0C
};

struct Ref_140647EB0
{
    Shared_140647EB0* pShared;

    Ref_140647EB0() {}
    Ref_140647EB0(const Ref_140647EB0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
    Ref_140647EB0(Ref_140647EB0&& other) noexcept : pShared(other.pShared) { other.pShared = nullptr; }
    ~Ref_140647EB0();
};

struct Pair_140647EB0
{
    float fX;
    float fY;
};

struct Quad_140647EB0
{
    float aValues[4];
};

struct Vec3_1406FED90 { float x, y, z; };
struct Five_1406FED90 { float a[5]; };
// A description record holding a counted reference.
struct Record_140647EB0
{
    int n00;                                    // 0x00
    Vec3_1406FED90 tPair04;                     // 0x04
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    unsigned char n20;                          // 0x20
    unsigned char n21;                          // 0x21
    unsigned char n22;                          // 0x22
    unsigned char n23;                          // 0x23
    Quad_140647EB0 tQuad24;                     // 0x24
    int n34;                                    // 0x34
    Pair_140647EB0 tPair38;                     // 0x38
    int n40;                                    // 0x40
    void* p48;                                  // 0x48
    Ref_140647EB0 tRef;                         // 0x50
    int n58;                                    // 0x58

    Record_140647EB0(const Record_140647EB0& other);
    Record_140647EB0(Record_140647EB0&& other) = default;
};

// Copy constructor: copies every field and takes another reference on the shared object.
// 0x0000000140647EB0
static __declspec(noinline) Record_140647EB0* sub_0000000140647EB0(Record_140647EB0* pThis, const Record_140647EB0* pOther)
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
inline Record_140647EB0::Record_140647EB0(const Record_140647EB0& other) { sub_0000000140647EB0(this, &other); }

struct Record_140647EB0;
Record_140647EB0* sub_00000001406FF0D0(void*, Record_140647EB0*, Record_140647EB0*, Record_140647EB0*);   // 0x00000001406FF0D0
void sub_00000001406F6270(long long *, long long, long long, long long);   // 0x00000001406F6270
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140647EB0>
{
public:
    typedef Record_140647EB0 value_type;
    allocator() {}
    Record_140647EB0* allocate(size_t n) { return static_cast<Record_140647EB0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_140647EB0), alignof(Record_140647EB0))); }
    void deallocate(Record_140647EB0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_140647EB0* std::vector<Record_140647EB0>::_Umove(Record_140647EB0* pFirst, Record_140647EB0* pLast, Record_140647EB0* pTo) { return (Record_140647EB0*)sub_00000001406FF0D0(nullptr, (Record_140647EB0*)(pFirst), (Record_140647EB0*)(pLast), (Record_140647EB0*)(pTo)); }
template<> __forceinline void std::vector<Record_140647EB0>::_Umove_if_noexcept(Record_140647EB0* pFirst, Record_140647EB0* pLast, Record_140647EB0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_140647EB0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_140647EB0>::_Change_array(Record_140647EB0* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001406F6270((long long *)(this), (long long)(pNew), (long long)(nSize), (long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_140647EB0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001406FED90
template Record_140647EB0* std::vector<Record_140647EB0>::_Emplace_reallocate<Record_140647EB0>(Record_140647EB0* const pWhere, Record_140647EB0&& tValue);
