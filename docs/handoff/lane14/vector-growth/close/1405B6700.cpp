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
struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330*, unsigned long long);   // 0x00000001400DD330
struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0*);   // 0x00000001404D6EC0
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
inline void* operator new(size_t, void* p, int) { return p; }
struct Node
{
    Node* pNext;                   // 0x00
    unsigned long long nKey;       // 0x08
    SharedRef tValue;              // 0x10
};
// A chained hash table keyed by 64-bit numbers.
struct Table_140547C30
{
    unsigned long long nBuckets;   // 0x00
    Node** ppBuckets;              // 0x08
    unsigned long long nSize;      // 0x10
    float fMaxLoad;                // 0x18

    Table_140547C30(const Table_140547C30& t)
    {
        nBuckets = t.nBuckets; nSize = t.nSize; ppBuckets = nullptr; fMaxLoad = t.fMaxLoad;
        sub_00000001400DD330(reinterpret_cast<U64HashTable_1400DD330*>(this), nBuckets);
        if (t.ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                Node** pTo = ppBuckets;
                for (const Node* p = t.ppBuckets[i]; p; p = p->pNext)
                    pTo[i] = ::new (sub_0000000140B3AC60()->Allocate(sizeof(Node), 16)) Node{pTo[i], p->nKey, p->tValue};
            }
        }
    }
    Table_140547C30(Table_140547C30&& t) : ppBuckets(nullptr)
    {
        nBuckets = t.nBuckets;
        fMaxLoad = t.fMaxLoad;
        nSize = t.nSize;
        ppBuckets = t.ppBuckets;
        t.nSize = 0;
        t.ppBuckets = nullptr;
    }
    ~Table_140547C30() { sub_00000001404D6EC0(reinterpret_cast<Map_1404D6EC0*>(this)); }
};

struct Table_14068E0F0;
Table_14068E0F0* sub_000000014054CBD0(void*, Table_14068E0F0*, Table_14068E0F0*, Table_14068E0F0*);   // 0x000000014054CBD0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Table_140547C30>
{
public:
    typedef Table_140547C30 value_type;
    allocator() {}
    Table_140547C30* allocate(size_t n) { return static_cast<Table_140547C30*>(sub_000000014066C7B0()->Allocate(n * sizeof(Table_140547C30), alignof(Table_140547C30))); }
    void deallocate(Table_140547C30* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Table_140547C30* std::vector<Table_140547C30>::_Umove(Table_140547C30* pFirst, Table_140547C30* pLast, Table_140547C30* pTo) { return (Table_140547C30*)sub_000000014054CBD0((void*)(pFirst), (Table_14068E0F0*)(pFirst), (Table_14068E0F0*)(pLast), (Table_14068E0F0*)(pTo)); }
template<> __forceinline void std::vector<Table_140547C30>::_Umove_if_noexcept(Table_140547C30* pFirst, Table_140547C30* pLast, Table_140547C30* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Table_140547C30>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Table_140547C30>::_Change_array(Table_140547C30* const pNew, const size_t nSize, const size_t nCapacity)
{
    Table_140547C30*& pFirst = _Mypair._Myval2._Myfirst;
    Table_140547C30*& pLast = _Mypair._Myval2._Mylast;
    Table_140547C30*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> __forceinline void std::_Destroy_range<std::allocator<Table_140547C30>>(Table_140547C30* pFirst, Table_140547C30* const pLast, std::allocator<Table_140547C30>& tAllocator)
{
    for (; pFirst != pLast; ++pFirst)
        std::allocator_traits<std::allocator<Table_140547C30>>::destroy(tAllocator, pFirst);
}
template __forceinline void std::vector<Table_140547C30>::_Destroy(Table_140547C30*, Table_140547C30*);
template<> [[noreturn]] void std::vector<Table_140547C30>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140547C30
template<> template<> Table_140547C30* std::vector<Table_140547C30>::_Emplace_reallocate<Table_140547C30>(Table_140547C30* const pWhere, Table_140547C30&& tValue)
{
    Table_140547C30*& pFirst = _Mypair._Myval2._Myfirst;
    Table_140547C30*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Table_140547C30* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Table_140547C30>>::construct(_Getal(), pNew + nWhere, std::forward<Table_140547C30>(tValue));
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
