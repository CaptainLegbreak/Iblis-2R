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
};
struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220*, unsigned long long);   // 0x00000001400F9220
struct Map_140545710;
void sub_0000000140545710(Map_140545710*);   // 0x0000000140545710
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
inline void* operator new(size_t, void* p, int) { return p; }
struct Node
{
    Node* pNext;                   // 0x00
    unsigned long long nKey;       // 0x08
    SharedRef tValue;              // 0x10
};
// A chained hash table keyed by 64-bit numbers.
struct Table_1405B6700
{
    unsigned long long nBuckets;   // 0x00
    Node** ppBuckets;              // 0x08
    unsigned long long nSize;      // 0x10
    float fMaxLoad;                // 0x18

    Table_1405B6700(const Table_1405B6700& t)
    {
        nBuckets = t.nBuckets; nSize = t.nSize; ppBuckets = nullptr; fMaxLoad = t.fMaxLoad;
        sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(this), nBuckets);
        if (t.ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node** pTo = ppBuckets;
                for (const Node* p = t.ppBuckets[i]; p; p = p->pNext)
                    pTo[i] = ::new (sub_0000000140BB4BD0()->Allocate(sizeof(Node), 16)) Node{pTo[i], p->nKey, p->tValue};
            }
        }
    }
    Table_1405B6700(Table_1405B6700&& t) : ppBuckets(nullptr)
    {
        nBuckets = t.nBuckets;
        fMaxLoad = t.fMaxLoad;
        nSize = t.nSize;
        ppBuckets = t.ppBuckets;
        t.nSize = 0;
        t.ppBuckets = nullptr;
    }
    ~Table_1405B6700() { sub_0000000140545710(reinterpret_cast<Map_140545710*>(this)); }
};

struct Table_1406FDD20;
Table_1406FDD20* sub_00000001405BB6A0(void*, Table_1406FDD20*, Table_1406FDD20*, Table_1406FDD20*);   // 0x00000001405BB6A0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Table_1405B6700>
{
public:
    typedef Table_1405B6700 value_type;
    allocator() {}
    Table_1405B6700* allocate(size_t n) { return static_cast<Table_1405B6700*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Table_1405B6700), alignof(Table_1405B6700))); }
    void deallocate(Table_1405B6700* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Table_1405B6700* std::vector<Table_1405B6700>::_Umove(Table_1405B6700* pFirst, Table_1405B6700* pLast, Table_1405B6700* pTo) { return (Table_1405B6700*)sub_00000001405BB6A0((void*)(pFirst), (Table_1406FDD20*)(pFirst), (Table_1406FDD20*)(pLast), (Table_1406FDD20*)(pTo)); }
template<> __forceinline void std::vector<Table_1405B6700>::_Umove_if_noexcept(Table_1405B6700* pFirst, Table_1405B6700* pLast, Table_1405B6700* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Table_1405B6700>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Table_1405B6700>::_Change_array(Table_1405B6700* const pNew, const size_t nSize, const size_t nCapacity)
{
    Table_1405B6700*& pFirst = _Mypair._Myval2._Myfirst;
    Table_1405B6700*& pLast = _Mypair._Myval2._Mylast;
    Table_1405B6700*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> __forceinline void std::_Destroy_range<std::allocator<Table_1405B6700>>(Table_1405B6700* pFirst, Table_1405B6700* const pLast, std::allocator<Table_1405B6700>& tAllocator)
{
    for (; pFirst != pLast; ++pFirst)
        std::allocator_traits<std::allocator<Table_1405B6700>>::destroy(tAllocator, pFirst);
}
template __forceinline void std::vector<Table_1405B6700>::_Destroy(Table_1405B6700*, Table_1405B6700*);
template<> [[noreturn]] void std::vector<Table_1405B6700>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405B6700
template<> template<> Table_1405B6700* std::vector<Table_1405B6700>::_Emplace_reallocate<Table_1405B6700>(Table_1405B6700* const pWhere, Table_1405B6700&& tValue)
{
    Table_1405B6700*& pFirst = _Mypair._Myval2._Myfirst;
    Table_1405B6700*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Table_1405B6700* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Table_1405B6700>>::construct(_Getal(), pNew + nWhere, std::forward<Table_1405B6700>(tValue));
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
