// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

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
struct Resource_1408AAD30 { void Release(); };   // 0x00000001408AAD30
struct Vector3 { float x, y, z; };
struct Record_1407C9FD0
{
    CountedRef tOwner;    // 0x00
    Vector3 tValue;       // 0x08
    int nFirst;           // 0x14
    int nSecond;          // 0x18
    Record_1407C9FD0(const Record_1407C9FD0&) = default;
    Record_1407C9FD0(Record_1407C9FD0&&) = default;
    ~Record_1407C9FD0() { if (tOwner.p) reinterpret_cast<Resource_1408AAD30*>(tOwner.p)->Release(); }
};

struct Record_1407C9FD0;
Record_1407C9FD0* sub_00000001407C9FD0(void*, Record_1407C9FD0*, Record_1407C9FD0*, Record_1407C9FD0*);   // 0x00000001407C9FD0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1407C9FD0>
{
public:
    typedef Record_1407C9FD0 value_type;
    allocator() {}
    Record_1407C9FD0* allocate(size_t n) { return static_cast<Record_1407C9FD0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1407C9FD0), alignof(Record_1407C9FD0))); }
    void deallocate(Record_1407C9FD0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1407C9FD0* std::vector<Record_1407C9FD0>::_Umove(Record_1407C9FD0* pFirst, Record_1407C9FD0* pLast, Record_1407C9FD0* pTo) { return (Record_1407C9FD0*)sub_00000001407C9FD0(nullptr, (Record_1407C9FD0*)(pFirst), (Record_1407C9FD0*)(pLast), (Record_1407C9FD0*)(pTo)); }
template<> __forceinline void std::vector<Record_1407C9FD0>::_Umove_if_noexcept(Record_1407C9FD0* pFirst, Record_1407C9FD0* pLast, Record_1407C9FD0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1407C9FD0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1407C9FD0>::_Change_array(Record_1407C9FD0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1407C9FD0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1407C9FD0*& pLast = _Mypair._Myval2._Mylast;
    Record_1407C9FD0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1407C9FD0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001407C9CF0
template Record_1407C9FD0* std::vector<Record_1407C9FD0>::_Emplace_reallocate<Record_1407C9FD0>(Record_1407C9FD0* const pWhere, Record_1407C9FD0&& tValue);
