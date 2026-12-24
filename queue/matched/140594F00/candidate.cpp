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

struct Hash_140594F00 {};
// The table's part: no elements, eight buckets wanted.
struct Buckets_140594F00
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Buckets_140594F00() : nBuckets(8)
    {
        nSize = 0;
        ppBuckets = nullptr;
        fMaxLoadFactor = 1.0f;
    }
};
struct Table_140594F00
{
    Hash_140594F00 tHash;                   // 0x00
    Buckets_140594F00 tBuckets;             // 0x08

    Table_140594F00() = default;
    Table_140594F00(const Table_140594F00& tOther);
    Table_140594F00(Table_140594F00&& tOther);
};

struct Map_0000000140557D50;
void sub_0000000140557D50(void*, Map_0000000140557D50*, const Map_0000000140557D50*);   // 0x0000000140557D50
struct Value_140557E30;
Value_140557E30* sub_00000001405621B0(void*, Value_140557E30*, Value_140557E30*, Value_140557E30*);   // 0x00000001405621B0
struct Entry_140562110;
struct Vector_140562110;
void sub_0000000140562110(Vector_140562110*, Entry_140562110*, unsigned long long, unsigned long long);   // 0x0000000140562110
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Table_140594F00>
{
public:
    typedef Table_140594F00 value_type;
    allocator() {}
    Table_140594F00* allocate(size_t n) { return static_cast<Table_140594F00*>(sub_000000014066C7B0()->Allocate(n * sizeof(Table_140594F00), alignof(Table_140594F00))); }
    void deallocate(Table_140594F00* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Table_140594F00>>::construct<Table_140594F00, const Table_140594F00&>(std::allocator<Table_140594F00>& tAllocator, Table_140594F00* const pWhere, const Table_140594F00& tValue) { sub_0000000140557D50(nullptr, (Map_0000000140557D50*)(pWhere), (const Map_0000000140557D50*)(&tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Table_140594F00>>::construct<Table_140594F00, Table_140594F00&>(std::allocator<Table_140594F00>& tAllocator, Table_140594F00* const pWhere, Table_140594F00& tValue) { sub_0000000140557D50(nullptr, (Map_0000000140557D50*)(pWhere), (const Map_0000000140557D50*)(&tValue)); }
template<> __forceinline Table_140594F00* std::vector<Table_140594F00>::_Umove(Table_140594F00* pFirst, Table_140594F00* pLast, Table_140594F00* pTo) { return (Table_140594F00*)sub_00000001405621B0(nullptr, (Value_140557E30*)(pFirst), (Value_140557E30*)(pLast), (Value_140557E30*)(pTo)); }
template<> __forceinline void std::vector<Table_140594F00>::_Umove_if_noexcept(Table_140594F00* pFirst, Table_140594F00* pLast, Table_140594F00* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Table_140594F00>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Table_140594F00>::_Change_array(Table_140594F00* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140562110((Vector_140562110*)(this), (Entry_140562110*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Table_140594F00>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140594F00
template<> template<> Table_140594F00* std::vector<Table_140594F00>::_Emplace_reallocate<>(Table_140594F00* const pWhere)
{
    Table_140594F00*& pFirst = _Mypair._Myval2._Myfirst;
    Table_140594F00*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Table_140594F00* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Table_140594F00>>::construct(_Getal(), pNew + nWhere);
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
