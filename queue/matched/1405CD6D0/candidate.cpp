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

struct Record_1405CD6D0;
void sub_00000001405CD620(void*, Record_1405CD6D0*);   // 0x00000001405CD620
struct Item_1404C5340
{
    void* aData[0x190 / 8];

    Item_1404C5340(Item_1404C5340&& other) noexcept;   // 0x00000001405B0B20
};
struct alignas(16) Record_1405CD6D0
{
    void* aData[0x190 / 8];

    Record_1405CD6D0() { sub_00000001405CD620(nullptr, (Record_1405CD6D0*)(this)); }
    Record_1405CD6D0(const Record_1405CD6D0& tOther) { ::new (static_cast<void*>(this)) Item_1404C5340(reinterpret_cast<Item_1404C5340&&>(const_cast<Record_1405CD6D0&>(tOther))); }
    ~Record_1405CD6D0();
};

struct Element_1404C9CF0;
void sub_00000001404C9CF0(Element_1404C9CF0*, Element_1404C9CF0*);   // 0x00000001404C9CF0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405CD6D0>
{
public:
    typedef Record_1405CD6D0 value_type;
    allocator() {}
    Record_1405CD6D0* allocate(size_t n) { return static_cast<Record_1405CD6D0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1405CD6D0), alignof(Record_1405CD6D0))); }
    void deallocate(Record_1405CD6D0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_1405CD6D0>>(Record_1405CD6D0* pFirst, Record_1405CD6D0* const pLast, std::allocator<Record_1405CD6D0>&) { sub_00000001404C9CF0((Element_1404C9CF0*)(pFirst), (Element_1404C9CF0*)(pLast)); }
template<> __forceinline Record_1405CD6D0* std::vector<Record_1405CD6D0>::_Umove(Record_1405CD6D0* pFirst, Record_1405CD6D0* pLast, Record_1405CD6D0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1405CD6D0>::_Umove_if_noexcept(Record_1405CD6D0* pFirst, Record_1405CD6D0* pLast, Record_1405CD6D0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1405CD6D0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1405CD6D0>::_Change_array(Record_1405CD6D0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1405CD6D0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405CD6D0*& pLast = _Mypair._Myval2._Mylast;
    Record_1405CD6D0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1405CD6D0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001405CD6D0
template Record_1405CD6D0* std::vector<Record_1405CD6D0>::_Emplace_reallocate<>(Record_1405CD6D0* const pWhere);
