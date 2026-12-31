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
struct Element_1407C4740
{
    struct Block { float a[5]; } tBlock;
    bool bFirst;          // 0x14
    bool bSecond;         // 0x15
    CountedRef tOwner;    // 0x18
};

struct Element_1407C4740;
struct Vector_1407C4740
{
    void ChangeArray(Element_1407C4740*, unsigned long long, unsigned long long);   // 0x00000001407C4740
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1407C4740>
{
public:
    typedef Element_1407C4740 value_type;
    allocator() {}
    Element_1407C4740* allocate(size_t n) { return static_cast<Element_1407C4740*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_1407C4740), alignof(Element_1407C4740))); }
    void deallocate(Element_1407C4740* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1407C4740* std::vector<Element_1407C4740>::_Umove(Element_1407C4740* pFirst, Element_1407C4740* pLast, Element_1407C4740* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1407C4740>::_Umove_if_noexcept(Element_1407C4740* pFirst, Element_1407C4740* pLast, Element_1407C4740* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1407C4740>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1407C4740>::_Change_array(Element_1407C4740* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_1407C4740*)this)->ChangeArray((Element_1407C4740*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Element_1407C4740>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001407C7740
template<> template<> Element_1407C4740* std::vector<Element_1407C4740>::_Emplace_reallocate<Element_1407C4740>(Element_1407C4740* const pWhere, Element_1407C4740&& tValue)
{
    Element_1407C4740*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1407C4740*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_1407C4740* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_1407C4740>>::construct(_Getal(), pNew + nWhere, std::forward<Element_1407C4740>(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        // non-original, no code: an empty loop; it keeps the jumps between the two moves as the original has them
        for (int nNone = 0; nNone < 0; ++nNone) { }
        _Umove(pWhere, pLast, pNew + nWhere + 1);
        // non-original, no code: an empty loop; it keeps the jumps between the two moves as the original has them
        for (int nNone = 0; nNone < 0; ++nNone) { }
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}
