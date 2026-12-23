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
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedExchangeAdd16, _InterlockedCompareExchange)
// The counts of a shared object.
struct RefCount
{
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
// A shared reference; a copy of one whose object is gone is empty.
struct SharedRef
{
    void* pObject;         // 0x00
    RefCount* pRefCount;   // 0x08

    SharedRef(const SharedRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedRef(SharedRef&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    ~SharedRef();
};
struct Counted
{
    char _pad00[0xC4];
    long nRefs;    // 0xC4
};
// A counted pointer.
struct CountedRef
{
    Counted* p;

    CountedRef(const CountedRef& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    CountedRef(CountedRef&& t) : p(t.p) { t.p = nullptr; }
};
struct Shared16
{
    char _pad00[0x28];
    short nRefs;    // 0x28
};
struct SharedRef16
{
    Shared16* p;

    SharedRef16(const SharedRef16& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd16(&p->nRefs, 1);
    }
    SharedRef16(SharedRef16&& t) : p(t.p) { t.p = nullptr; }
    ~SharedRef16();
};
struct Resource_14091C340 { void Release(); };   // 0x000000014091C340
struct Vector3 { float x, y, z; };
struct Record_14083B190
{
    CountedRef tOwner;    // 0x00
    Vector3 tValue;       // 0x08
    int nFirst;           // 0x14
    int nSecond;          // 0x18
    Record_14083B190(const Record_14083B190&) = default;
    Record_14083B190(Record_14083B190&&) = default;
    ~Record_14083B190() { if (tOwner.p) reinterpret_cast<Resource_14091C340*>(tOwner.p)->Release(); }
};

struct Record_14083B190;
Record_14083B190* sub_000000014083B190(void*, Record_14083B190*, Record_14083B190*, Record_14083B190*);   // 0x000000014083B190
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14083B190>
{
public:
    typedef Record_14083B190 value_type;
    allocator() {}
    Record_14083B190* allocate(size_t n) { return static_cast<Record_14083B190*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_14083B190), alignof(Record_14083B190))); }
    void deallocate(Record_14083B190* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_14083B190* std::vector<Record_14083B190>::_Umove(Record_14083B190* pFirst, Record_14083B190* pLast, Record_14083B190* pTo) { return (Record_14083B190*)sub_000000014083B190(nullptr, (Record_14083B190*)(pFirst), (Record_14083B190*)(pLast), (Record_14083B190*)(pTo)); }
template<> __forceinline void std::vector<Record_14083B190>::_Umove_if_noexcept(Record_14083B190* pFirst, Record_14083B190* pLast, Record_14083B190* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_14083B190>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_14083B190>::_Change_array(Record_14083B190* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14083B190*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14083B190*& pLast = _Mypair._Myval2._Mylast;
    Record_14083B190*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_14083B190>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014083AEB0
template Record_14083B190* std::vector<Record_14083B190>::_Emplace_reallocate<Record_14083B190>(Record_14083B190* const pWhere, Record_14083B190&& tValue);
