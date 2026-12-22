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

struct Record_1405C5C40;
Record_1405C5C40* sub_00000001405C5C40(Record_1405C5C40*, const Record_1405C5C40*);   // 0x00000001405C5C40
struct Object_14057D950;
Object_14057D950* sub_000000014057D950(Object_14057D950*, Object_14057D950*);   // 0x000000014057D950
struct Record_1405D02F0
{
    void* aData[27];

    Record_1405D02F0(const Record_1405D02F0& tOther) { sub_00000001405C5C40((Record_1405C5C40*)(this), (const Record_1405C5C40*)(&tOther)); }
    Record_1405D02F0(Record_1405D02F0&& tOther) { sub_000000014057D950((Object_14057D950*)(this), (Object_14057D950*)(&tOther)); }
    Record_1405D02F0& operator=(Record_1405D02F0&& tOther);
    ~Record_1405D02F0();
};

struct Entry1405972F0;
void sub_00000001405972F0(Entry1405972F0*, Entry1405972F0*);   // 0x00000001405972F0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405D02F0>
{
public:
    typedef Record_1405D02F0 value_type;
    allocator() {}
    Record_1405D02F0* allocate(size_t n) { return static_cast<Record_1405D02F0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405D02F0), alignof(Record_1405D02F0))); }
    void deallocate(Record_1405D02F0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_1405D02F0>>(Record_1405D02F0* pFirst, Record_1405D02F0* const pLast, std::allocator<Record_1405D02F0>&) { sub_00000001405972F0((Entry1405972F0*)(pFirst), (Entry1405972F0*)(pLast)); }
template<> __forceinline Record_1405D02F0* std::vector<Record_1405D02F0>::_Umove(Record_1405D02F0* pFirst, Record_1405D02F0* pLast, Record_1405D02F0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1405D02F0>::_Umove_if_noexcept(Record_1405D02F0* pFirst, Record_1405D02F0* pLast, Record_1405D02F0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1405D02F0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1405D02F0>::_Change_array(Record_1405D02F0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1405D02F0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405D02F0*& pLast = _Mypair._Myval2._Mylast;
    Record_1405D02F0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1405D02F0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405D02F0
template Record_1405D02F0* std::vector<Record_1405D02F0>::_Emplace_reallocate<Record_1405D02F0>(Record_1405D02F0* const pWhere, Record_1405D02F0&& tValue);
