// std::vector<T>::emplace_back with the game's allocator, its growth inlined.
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

struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890*, const View_140111C30*);   // 0x0000000140111C30
struct String_1402A5050
{
    void* aData[0xB8 / 8];

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    String_1402A5050(const String_1402A5050& tOther) { sub_0000000140111C30((String_140035890*)(this), (const View_140111C30*)(&tOther)); }
};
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
struct Object_1405B6F60
{
    String_1402A5050 tPath;    // 0x00
    int nValue;                // 0xB8
    bool bValue;               // 0xBC
    CountedRef tOwner;         // 0xC0
};

struct Object_1405B6F60;
struct Mover_14083B200
{
    Object_1405B6F60* Move(Object_1405B6F60*, Object_1405B6F60*, Object_1405B6F60*);   // 0x000000014083B200
};
void sub_0000000140835860(void*, const Object_1405B6F60*, const Object_1405B6F60*, Object_1405B6F60*);   // 0x0000000140835860
struct Vector_1408357D0;
void sub_00000001408357D0(Vector_1408357D0*, Object_1405B6F60*, unsigned long long, unsigned long long);   // 0x00000001408357D0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_1405B6F60>
{
public:
    typedef Object_1405B6F60 value_type;
    allocator() {}
    Object_1405B6F60* allocate(size_t n) { return static_cast<Object_1405B6F60*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Object_1405B6F60), alignof(Object_1405B6F60))); }
    void deallocate(Object_1405B6F60* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Object_1405B6F60* std::vector<Object_1405B6F60>::_Umove(Object_1405B6F60* pFirst, Object_1405B6F60* pLast, Object_1405B6F60* pTo) { return (Object_1405B6F60*)static_cast<Mover_14083B200*>(nullptr)->Move((Object_1405B6F60*)(pFirst), (Object_1405B6F60*)(pLast), (Object_1405B6F60*)(pTo)); }
template<> __forceinline void std::vector<Object_1405B6F60>::_Umove_if_noexcept(Object_1405B6F60* pFirst, Object_1405B6F60* pLast, Object_1405B6F60* pTo) { sub_0000000140835860(nullptr, (const Object_1405B6F60*)(pFirst), (const Object_1405B6F60*)(pLast), (Object_1405B6F60*)(pTo)); }
template<> __forceinline void std::vector<Object_1405B6F60>::_Change_array(Object_1405B6F60* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001408357D0((Vector_1408357D0*)(this), (Object_1405B6F60*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Object_1405B6F60>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Object_1405B6F60* std::vector<Object_1405B6F60>::_Emplace_reallocate<Object_1405B6F60>(Object_1405B6F60* const pWhere, Object_1405B6F60&& tValue)
{
    Object_1405B6F60*& pFirst = _Mypair._Myval2._Myfirst;
    Object_1405B6F60*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Object_1405B6F60* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Object_1405B6F60>>::construct(_Getal(), pNew + nWhere, std::forward<Object_1405B6F60>(tValue));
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

template decltype(auto)
// 0x000000014083A250
std::vector<Object_1405B6F60>::emplace_back<Object_1405B6F60>(Object_1405B6F60&& tValue);
