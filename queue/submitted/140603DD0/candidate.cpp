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

struct Hash_140603DD0 {};
// The table's part: no elements, eight buckets wanted.
struct Buckets_140603DD0
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Buckets_140603DD0() : nBuckets(8)
    {
        nSize = 0;
        ppBuckets = nullptr;
        fMaxLoadFactor = 1.0f;
    }
};
struct Table_140603DD0
{
    Hash_140603DD0 tHash;                   // 0x00
    Buckets_140603DD0 tBuckets;             // 0x08

    Table_140603DD0() = default;
    Table_140603DD0(const Table_140603DD0& tOther);
    Table_140603DD0(Table_140603DD0&& tOther);
};

struct Map_00000001405C6900;
void sub_00000001405C6900(void*, Map_00000001405C6900*, const Map_00000001405C6900*);   // 0x00000001405C6900
struct Table_140603DD0;
Table_140603DD0* sub_00000001405D0D60(void*, Table_140603DD0*, Table_140603DD0*, Table_140603DD0*);   // 0x00000001405D0D60
struct Entry_1405D0CC0;
struct Vector_1405D0CC0;
void sub_00000001405D0CC0(Vector_1405D0CC0*, Entry_1405D0CC0*, unsigned long long, unsigned long long);   // 0x00000001405D0CC0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Table_140603DD0>
{
public:
    typedef Table_140603DD0 value_type;
    allocator() {}
    Table_140603DD0* allocate(size_t n) { return static_cast<Table_140603DD0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Table_140603DD0), alignof(Table_140603DD0))); }
    void deallocate(Table_140603DD0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Table_140603DD0>>::construct<Table_140603DD0, const Table_140603DD0&>(std::allocator<Table_140603DD0>& tAllocator, Table_140603DD0* const pWhere, const Table_140603DD0& tValue) { sub_00000001405C6900(nullptr, (Map_00000001405C6900*)(pWhere), (const Map_00000001405C6900*)(&tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Table_140603DD0>>::construct<Table_140603DD0, Table_140603DD0&>(std::allocator<Table_140603DD0>& tAllocator, Table_140603DD0* const pWhere, Table_140603DD0& tValue) { sub_00000001405C6900(nullptr, (Map_00000001405C6900*)(pWhere), (const Map_00000001405C6900*)(&tValue)); }
template<> __forceinline Table_140603DD0* std::vector<Table_140603DD0>::_Umove(Table_140603DD0* pFirst, Table_140603DD0* pLast, Table_140603DD0* pTo) { return (Table_140603DD0*)sub_00000001405D0D60(nullptr, (Table_140603DD0*)(pFirst), (Table_140603DD0*)(pLast), (Table_140603DD0*)(pTo)); }
template<> __forceinline void std::vector<Table_140603DD0>::_Umove_if_noexcept(Table_140603DD0* pFirst, Table_140603DD0* pLast, Table_140603DD0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Table_140603DD0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Table_140603DD0>::_Change_array(Table_140603DD0* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405D0CC0((Vector_1405D0CC0*)(this), (Entry_1405D0CC0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Table_140603DD0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x0000000140603DD0
template<> template<> Table_140603DD0* std::vector<Table_140603DD0>::_Emplace_reallocate<>(Table_140603DD0* const pWhere)
{
    Table_140603DD0*& pFirst = _Mypair._Myval2._Myfirst;
    Table_140603DD0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Table_140603DD0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Table_140603DD0>>::construct(_Getal(), pNew + nWhere);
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
