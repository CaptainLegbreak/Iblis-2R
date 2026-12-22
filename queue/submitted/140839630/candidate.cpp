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
struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890*, const View_140111C30*);   // 0x0000000140111C30
struct String_1402A5050
{
    void* aData[0xB8 / 8];

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    String_1402A5050(const String_1402A5050& tOther) { sub_0000000140111C30((String_140035890*)(this), (const View_140111C30*)(&tOther)); }
};
struct Object_140C9D400;
void sub_0000000140539A60(Object_140C9D400*);   // 0x0000000140539A60
struct Record_140839D60
{
    String_1402A5050 tPath;    // 0x00
    SharedRef tObject;         // 0xB8
    Record_140839D60(const Record_140839D60&) = default;
    Record_140839D60(Record_140839D60&&) = default;
    ~Record_140839D60() { sub_0000000140539A60((Object_140C9D400*)(this)); }
};

struct Record_140839D60;
Record_140839D60* sub_0000000140839D60(void*, Record_140839D60*, Record_140839D60*, Record_140839D60*);   // 0x0000000140839D60
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140839D60>
{
public:
    typedef Record_140839D60 value_type;
    allocator() {}
    Record_140839D60* allocate(size_t n) { return static_cast<Record_140839D60*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_140839D60), alignof(Record_140839D60))); }
    void deallocate(Record_140839D60* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_140839D60* std::vector<Record_140839D60>::_Umove(Record_140839D60* pFirst, Record_140839D60* pLast, Record_140839D60* pTo) { return (Record_140839D60*)sub_0000000140839D60(nullptr, (Record_140839D60*)(pFirst), (Record_140839D60*)(pLast), (Record_140839D60*)(pTo)); }
template<> __forceinline void std::vector<Record_140839D60>::_Umove_if_noexcept(Record_140839D60* pFirst, Record_140839D60* pLast, Record_140839D60* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_140839D60>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_140839D60>::_Change_array(Record_140839D60* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_140839D60*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140839D60*& pLast = _Mypair._Myval2._Mylast;
    Record_140839D60*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_140839D60>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x0000000140839630
template<> template<> Record_140839D60* std::vector<Record_140839D60>::_Emplace_reallocate<Record_140839D60>(Record_140839D60* const pWhere, Record_140839D60&& tValue)
{
    Record_140839D60*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140839D60*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    size_t const& nWhereR = nWhere;
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_140839D60* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_140839D60>>::construct(_Getal(), pNew + nWhereR, std::forward<Record_140839D60>(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhereR + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhereR;
}
