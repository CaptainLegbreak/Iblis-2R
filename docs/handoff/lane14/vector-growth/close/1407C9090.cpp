// std::vector<T>::emplace_back with the game's allocator, its growth inlined.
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

struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0*, const View_1400F2880*);   // 0x00000001400F2880
struct String_14025D300
{
    void* aData[0xB8 / 8];

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    String_14025D300(const String_14025D300& tOther) { sub_00000001400F2880((String_1400357E0*)(this), (const View_1400F2880*)(&tOther)); }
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
struct Object_140548490
{
    String_14025D300 tPath;    // 0x00
    int nValue;                // 0xB8
    bool bValue;               // 0xBC
    CountedRef tOwner;         // 0xC0
};

struct Object_140548490;
struct Mover_1407CA040
{
    Object_140548490* Move(Object_140548490*, Object_140548490*, Object_140548490*);   // 0x00000001407CA040
};
void sub_00000001407C46A0(void*, const Object_140548490*, const Object_140548490*, Object_140548490*);   // 0x00000001407C46A0
struct Vector_1407C4610;
void sub_00000001407C4610(Vector_1407C4610*, Object_140548490*, unsigned long long, unsigned long long);   // 0x00000001407C4610
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_140548490>
{
public:
    typedef Object_140548490 value_type;
    allocator() {}
    Object_140548490* allocate(size_t n) { return static_cast<Object_140548490*>(sub_000000014066C7B0()->Allocate(n * sizeof(Object_140548490), alignof(Object_140548490))); }
    void deallocate(Object_140548490* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Object_140548490* std::vector<Object_140548490>::_Umove(Object_140548490* pFirst, Object_140548490* pLast, Object_140548490* pTo) { return (Object_140548490*)static_cast<Mover_1407CA040*>(nullptr)->Move((Object_140548490*)(pFirst), (Object_140548490*)(pLast), (Object_140548490*)(pTo)); }
template<> __forceinline void std::vector<Object_140548490>::_Umove_if_noexcept(Object_140548490* pFirst, Object_140548490* pLast, Object_140548490* pTo) { sub_00000001407C46A0(nullptr, (const Object_140548490*)(pFirst), (const Object_140548490*)(pLast), (Object_140548490*)(pTo)); }
template<> __forceinline void std::vector<Object_140548490>::_Change_array(Object_140548490* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001407C4610((Vector_1407C4610*)(this), (Object_140548490*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Object_140548490>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Object_140548490* std::vector<Object_140548490>::_Emplace_reallocate<Object_140548490>(Object_140548490* const pWhere, Object_140548490&& tValue)
{
    Object_140548490*& pFirst = _Mypair._Myval2._Myfirst;
    Object_140548490*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Object_140548490* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Object_140548490>>::construct(_Getal(), pNew + nWhere, std::forward<Object_140548490>(tValue));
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
// 0x00000001407C9090
std::vector<Object_140548490>::emplace_back<Object_140548490>(Object_140548490&& tValue);
