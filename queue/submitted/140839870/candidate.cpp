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

struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890*, const View_140111C30*);   // 0x0000000140111C30
struct String_1402A5050
{
    void* aData[0xB8 / 8];

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    String_1402A5050(const String_1402A5050& tOther) { sub_0000000140111C30((String_140035890*)(this), (const View_140111C30*)(&tOther)); }
};
struct Item_14083A1C0
{
    int nValue;                // 0x00
    String_1402A5050 tPath;    // 0x08
    Item_14083A1C0(const Item_14083A1C0&) = default;
    Item_14083A1C0(Item_14083A1C0&&) = default;
    ~Item_14083A1C0();
};

struct Element_140834E10;
void sub_0000000140834E10(Element_140834E10*, Element_140834E10*);   // 0x0000000140834E10
struct Item_14083A1C0;
Item_14083A1C0* sub_000000014083A1C0(void*, Item_14083A1C0*, Item_14083A1C0*, Item_14083A1C0*);   // 0x000000014083A1C0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Item_14083A1C0>
{
public:
    typedef Item_14083A1C0 value_type;
    allocator() {}
    Item_14083A1C0* allocate(size_t n) { return static_cast<Item_14083A1C0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Item_14083A1C0), alignof(Item_14083A1C0))); }
    void deallocate(Item_14083A1C0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Item_14083A1C0>>(Item_14083A1C0* pFirst, Item_14083A1C0* const pLast, std::allocator<Item_14083A1C0>&) { sub_0000000140834E10((Element_140834E10*)(pFirst), (Element_140834E10*)(pLast)); }
template<> __forceinline Item_14083A1C0* std::vector<Item_14083A1C0>::_Umove(Item_14083A1C0* pFirst, Item_14083A1C0* pLast, Item_14083A1C0* pTo) { return (Item_14083A1C0*)sub_000000014083A1C0(nullptr, (Item_14083A1C0*)(pFirst), (Item_14083A1C0*)(pLast), (Item_14083A1C0*)(pTo)); }
template<> __forceinline void std::vector<Item_14083A1C0>::_Umove_if_noexcept(Item_14083A1C0* pFirst, Item_14083A1C0* pLast, Item_14083A1C0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Item_14083A1C0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Item_14083A1C0>::_Change_array(Item_14083A1C0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Item_14083A1C0*& pFirst = _Mypair._Myval2._Myfirst;
    Item_14083A1C0*& pLast = _Mypair._Myval2._Mylast;
    Item_14083A1C0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Item_14083A1C0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x0000000140839870
template Item_14083A1C0* std::vector<Item_14083A1C0>::_Emplace_reallocate<Item_14083A1C0>(Item_14083A1C0* const pWhere, Item_14083A1C0&& tValue);
