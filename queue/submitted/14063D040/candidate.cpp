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

struct Record_14063D040;
void sub_000000014063CF90(void*, Record_14063D040*);   // 0x000000014063CF90
struct Item_140533BE0
{
    void* aData[0x190 / 8];

    Item_140533BE0(Item_140533BE0&& other) noexcept;   // 0x0000000140620470
};
struct alignas(16) Record_14063D040
{
    void* aData[0x190 / 8];

    Record_14063D040() { sub_000000014063CF90(nullptr, (Record_14063D040*)(this)); }
    Record_14063D040(const Record_14063D040& tOther) { ::new (static_cast<void*>(this)) Item_140533BE0(reinterpret_cast<Item_140533BE0&&>(const_cast<Record_14063D040&>(tOther))); }
    ~Record_14063D040();
};

struct Element_140538590;
void sub_0000000140538590(Element_140538590*, Element_140538590*);   // 0x0000000140538590
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14063D040>
{
public:
    typedef Record_14063D040 value_type;
    allocator() {}
    Record_14063D040* allocate(size_t n) { return static_cast<Record_14063D040*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_14063D040), alignof(Record_14063D040))); }
    void deallocate(Record_14063D040* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_14063D040>>(Record_14063D040* pFirst, Record_14063D040* const pLast, std::allocator<Record_14063D040>&) { sub_0000000140538590((Element_140538590*)(pFirst), (Element_140538590*)(pLast)); }
template<> __forceinline Record_14063D040* std::vector<Record_14063D040>::_Umove(Record_14063D040* pFirst, Record_14063D040* pLast, Record_14063D040* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_14063D040>::_Umove_if_noexcept(Record_14063D040* pFirst, Record_14063D040* pLast, Record_14063D040* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_14063D040>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_14063D040>::_Change_array(Record_14063D040* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14063D040*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14063D040*& pLast = _Mypair._Myval2._Mylast;
    Record_14063D040*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_14063D040>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014063D040
template Record_14063D040* std::vector<Record_14063D040>::_Emplace_reallocate<>(Record_14063D040* const pWhere);
