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


struct Object_140172910;
void sub_0000000140172910(Object_140172910* pThis);   // 0x0000000140172910
struct Object_140172870;
Object_140172870* sub_0000000140172870(Object_140172870* pThis, Object_140172870* pOther);   // 0x0000000140172870
// The vector's element.
struct Element_14068EDA0
{
    void* aData[34];

    Element_14068EDA0(Element_14068EDA0&& tOther) { sub_0000000140172870((Object_140172870*)this, (Object_140172870*)&tOther); }
    Element_14068EDA0(const Element_14068EDA0& tOther);   // 0x000000014068CC20
    ~Element_14068EDA0() { sub_0000000140172910((Object_140172910*)this); }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14068EDA0>
{
public:
    typedef Element_14068EDA0 value_type;
    allocator() {}
    Element_14068EDA0* allocate(size_t n) { return static_cast<Element_14068EDA0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14068EDA0), alignof(Element_14068EDA0))); }
    void deallocate(Element_14068EDA0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_14068EDA0* std::vector<Element_14068EDA0>::_Umove(Element_14068EDA0* pFirst, Element_14068EDA0* pLast, Element_14068EDA0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_14068EDA0>::_Umove_if_noexcept(Element_14068EDA0* pFirst, Element_14068EDA0* pLast, Element_14068EDA0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_14068EDA0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_14068EDA0>::_Change_array(Element_14068EDA0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_14068EDA0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_14068EDA0*& pLast = _Mypair._Myval2._Mylast;
    Element_14068EDA0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Element_14068EDA0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014068EDA0
template Element_14068EDA0* std::vector<Element_14068EDA0>::_Emplace_reallocate<Element_14068EDA0>(Element_14068EDA0* const pWhere, Element_14068EDA0&& tValue);
