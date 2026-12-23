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
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct StringView_140237810;
struct String_140237810;
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810
template <class T> struct OneMember { T v; };
// A string that owns its storage unless the capacity is negative.
struct Inner_14051EDB0
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    Inner_14051EDB0(const Inner_14051EDB0& tOther) { sub_0000000140237810(reinterpret_cast<String_140237810*>(this), reinterpret_cast<const StringView_140237810*>(&tOther)); }
};
struct Object_1405B6FD0
{
    int nValue;               // 0x00
    Inner_14051EDB0 tName;    // 0x08
    WeakRef tOwner;           // 0x60
    Object_1405B6FD0(const Object_1405B6FD0&) = default;
    Object_1405B6FD0(Object_1405B6FD0&&) = default;
    ~Object_1405B6FD0();
};

struct Element_1405B6FD0;
void sub_00000001405B6FD0(Element_1405B6FD0*, Element_1405B6FD0*);   // 0x00000001405B6FD0
struct Object_1405B6FD0;
struct Mover_1408C19A0
{
    Object_1405B6FD0* Move(Object_1405B6FD0*, Object_1405B6FD0*, Object_1405B6FD0*);   // 0x00000001408C19A0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_1405B6FD0>
{
public:
    typedef Object_1405B6FD0 value_type;
    allocator() {}
    Object_1405B6FD0* allocate(size_t n) { return static_cast<Object_1405B6FD0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Object_1405B6FD0), alignof(Object_1405B6FD0))); }
    void deallocate(Object_1405B6FD0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Object_1405B6FD0>>(Object_1405B6FD0* pFirst, Object_1405B6FD0* const pLast, std::allocator<Object_1405B6FD0>&) { sub_00000001405B6FD0((Element_1405B6FD0*)(pFirst), (Element_1405B6FD0*)(pLast)); }
template<> __forceinline Object_1405B6FD0* std::vector<Object_1405B6FD0>::_Umove(Object_1405B6FD0* pFirst, Object_1405B6FD0* pLast, Object_1405B6FD0* pTo) { return (Object_1405B6FD0*)static_cast<Mover_1408C19A0*>(nullptr)->Move((Object_1405B6FD0*)(pFirst), (Object_1405B6FD0*)(pLast), (Object_1405B6FD0*)(pTo)); }
template<> __forceinline void std::vector<Object_1405B6FD0>::_Umove_if_noexcept(Object_1405B6FD0* pFirst, Object_1405B6FD0* pLast, Object_1405B6FD0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Object_1405B6FD0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Object_1405B6FD0>::_Change_array(Object_1405B6FD0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Object_1405B6FD0*& pFirst = _Mypair._Myval2._Myfirst;
    Object_1405B6FD0*& pLast = _Mypair._Myval2._Mylast;
    Object_1405B6FD0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Object_1405B6FD0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408BF190
template Object_1405B6FD0* std::vector<Object_1405B6FD0>::_Emplace_reallocate<Object_1405B6FD0>(Object_1405B6FD0* const pWhere, Object_1405B6FD0&& tValue);
