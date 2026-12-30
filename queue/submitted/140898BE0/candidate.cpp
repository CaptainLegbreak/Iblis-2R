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
// iblis: differs the allocator of the registry, by its first interface, as the other vectors here use it

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedExchangeAdd16, _InterlockedCompareExchange)
// The counts of a shared object.
struct RefCount
{
    virtual void Destroy();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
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
    ~CountedRef();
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
struct WeakRef
{
    void* pObject;         // 0x00
    RefCount* pRefCount;   // 0x08

    WeakRef(const WeakRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount)
            _InterlockedExchangeAdd(&pRefCount->nWeaks, 1);
    }
    WeakRef(WeakRef&& t) : pObject(t.pObject), pRefCount(t.pRefCount) { t.pRefCount = nullptr; }
    ~WeakRef()
    {
        if (pRefCount)
            pRefCount->ReleaseWeak();
    }
};
struct Record_140898BE0
{
    WeakRef tOwner;    // 0x00
    bool bValue;       // 0x10
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140898BE0>
{
public:
    typedef Record_140898BE0 value_type;
    allocator() {}
    Record_140898BE0* allocate(size_t n) { return static_cast<Record_140898BE0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_140898BE0), alignof(Record_140898BE0))); }
    void deallocate(Record_140898BE0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_140898BE0* std::vector<Record_140898BE0>::_Umove(Record_140898BE0* pFirst, Record_140898BE0* pLast, Record_140898BE0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_140898BE0>::_Umove_if_noexcept(Record_140898BE0* pFirst, Record_140898BE0* pLast, Record_140898BE0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_140898BE0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_140898BE0>::_Change_array(Record_140898BE0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_140898BE0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140898BE0*& pLast = _Mypair._Myval2._Mylast;
    Record_140898BE0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        if (pFirst != pLast)
        {
            _Destroy(pFirst, pLast);
            // non-original, no code: an empty loop; it keeps the compiler from joining the two ways to the free below
            for (int nNone = 0; nNone < 0; ++nNone) { }
            if (!pFirst)
                goto stored;
        }
        void* const pMemory = pFirst;
        sub_000000014066C7B0()->Free(pMemory);
    }
stored:
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_140898BE0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140898BE0
template<> template<> Record_140898BE0* std::vector<Record_140898BE0>::_Emplace_reallocate<Record_140898BE0>(Record_140898BE0* const pWhere, Record_140898BE0&& tValue)
{
    Record_140898BE0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140898BE0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_140898BE0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_140898BE0>>::construct(_Getal(), pNew + nWhere, std::forward<Record_140898BE0>(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}
