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

struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0*, const View_1400F2880*);   // 0x00000001400F2880
struct String_14025D300
{
    void* aData[0xB8 / 8];

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    String_14025D300(const String_14025D300& tOther) { sub_00000001400F2880((String_1400357E0*)(this), (const View_1400F2880*)(&tOther)); }
};
struct Item_1407C9000
{
    int nValue;                // 0x00
    String_14025D300 tPath;    // 0x08
    Item_1407C9000(const Item_1407C9000&) = default;
    Item_1407C9000(Item_1407C9000&&) = default;
    ~Item_1407C9000();
};

struct Element_1407C3CD0;
void sub_00000001407C3CD0(Element_1407C3CD0*, Element_1407C3CD0*);   // 0x00000001407C3CD0
struct Item_1407C9000;
Item_1407C9000* sub_00000001407C9000(void*, Item_1407C9000*, Item_1407C9000*, Item_1407C9000*);   // 0x00000001407C9000
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Item_1407C9000>
{
public:
    typedef Item_1407C9000 value_type;
    allocator() {}
    Item_1407C9000* allocate(size_t n) { return static_cast<Item_1407C9000*>(sub_000000014066C7B0()->Allocate(n * sizeof(Item_1407C9000), alignof(Item_1407C9000))); }
    void deallocate(Item_1407C9000* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Item_1407C9000>>(Item_1407C9000* pFirst, Item_1407C9000* const pLast, std::allocator<Item_1407C9000>&) { sub_00000001407C3CD0((Element_1407C3CD0*)(pFirst), (Element_1407C3CD0*)(pLast)); }
template<> __forceinline Item_1407C9000* std::vector<Item_1407C9000>::_Umove(Item_1407C9000* pFirst, Item_1407C9000* pLast, Item_1407C9000* pTo) { return (Item_1407C9000*)sub_00000001407C9000(nullptr, (Item_1407C9000*)(pFirst), (Item_1407C9000*)(pLast), (Item_1407C9000*)(pTo)); }
template<> __forceinline void std::vector<Item_1407C9000>::_Umove_if_noexcept(Item_1407C9000* pFirst, Item_1407C9000* pLast, Item_1407C9000* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Item_1407C9000>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Item_1407C9000>::_Change_array(Item_1407C9000* const pNew, const size_t nSize, const size_t nCapacity)
{
    Item_1407C9000*& pFirst = _Mypair._Myval2._Myfirst;
    Item_1407C9000*& pLast = _Mypair._Myval2._Mylast;
    Item_1407C9000*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Item_1407C9000>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001407C86B0
template Item_1407C9000* std::vector<Item_1407C9000>::_Emplace_reallocate<Item_1407C9000>(Item_1407C9000* const pWhere, Item_1407C9000&& tValue);
