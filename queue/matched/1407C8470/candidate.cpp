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
struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0*, const View_1400F2880*);   // 0x00000001400F2880
struct String_14025D300
{
    void* aData[0xB8 / 8];

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    String_14025D300(const String_14025D300& tOther) { sub_00000001400F2880((String_1400357E0*)(this), (const View_1400F2880*)(&tOther)); }
};
struct Object_140C21930;
void sub_00000001404CB1C0(Object_140C21930*);   // 0x00000001404CB1C0
struct Record_1407C8BA0
{
    String_14025D300 tPath;    // 0x00
    SharedRef tObject;         // 0xB8
    Record_1407C8BA0(const Record_1407C8BA0&) = default;
    Record_1407C8BA0(Record_1407C8BA0&&) = default;
    ~Record_1407C8BA0() { sub_00000001404CB1C0((Object_140C21930*)(this)); }
};

struct Record_1407C8BA0;
Record_1407C8BA0* sub_00000001407C8BA0(void*, Record_1407C8BA0*, Record_1407C8BA0*, Record_1407C8BA0*);   // 0x00000001407C8BA0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1407C8BA0>
{
public:
    typedef Record_1407C8BA0 value_type;
    allocator() {}
    Record_1407C8BA0* allocate(size_t n) { return static_cast<Record_1407C8BA0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1407C8BA0), alignof(Record_1407C8BA0))); }
    void deallocate(Record_1407C8BA0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1407C8BA0* std::vector<Record_1407C8BA0>::_Umove(Record_1407C8BA0* pFirst, Record_1407C8BA0* pLast, Record_1407C8BA0* pTo) { return (Record_1407C8BA0*)sub_00000001407C8BA0(nullptr, (Record_1407C8BA0*)(pFirst), (Record_1407C8BA0*)(pLast), (Record_1407C8BA0*)(pTo)); }
template<> __forceinline void std::vector<Record_1407C8BA0>::_Umove_if_noexcept(Record_1407C8BA0* pFirst, Record_1407C8BA0* pLast, Record_1407C8BA0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1407C8BA0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1407C8BA0>::_Change_array(Record_1407C8BA0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1407C8BA0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1407C8BA0*& pLast = _Mypair._Myval2._Mylast;
    Record_1407C8BA0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1407C8BA0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001407C8470
template<> template<> Record_1407C8BA0* std::vector<Record_1407C8BA0>::_Emplace_reallocate<Record_1407C8BA0>(Record_1407C8BA0* const pWhere, Record_1407C8BA0&& tValue)
{
    Record_1407C8BA0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1407C8BA0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    size_t const& nWhereR = nWhere;
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_1407C8BA0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_1407C8BA0>>::construct(_Getal(), pNew + nWhereR, std::forward<Record_1407C8BA0>(tValue));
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
