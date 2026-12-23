// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0


struct Object_1401B0260;
void sub_00000001401B0260(Object_1401B0260* pThis);   // 0x00000001401B0260
struct Object_1401B01C0;
Object_1401B01C0* sub_00000001401B01C0(Object_1401B01C0* pThis, Object_1401B01C0* pOther);   // 0x00000001401B01C0
// The vector's element.
struct Element_1406FE9D0
{
    void* aData[34];

    Element_1406FE9D0(Element_1406FE9D0&& tOther) { sub_00000001401B01C0((Object_1401B01C0*)this, (Object_1401B01C0*)&tOther); }
    Element_1406FE9D0(const Element_1406FE9D0& tOther);   // 0x00000001406FC850
    ~Element_1406FE9D0() { sub_00000001401B0260((Object_1401B0260*)this); }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1406FE9D0>
{
public:
    typedef Element_1406FE9D0 value_type;
    allocator() {}
    Element_1406FE9D0* allocate(size_t n) { return static_cast<Element_1406FE9D0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1406FE9D0), alignof(Element_1406FE9D0))); }
    void deallocate(Element_1406FE9D0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1406FE9D0* std::vector<Element_1406FE9D0>::_Umove(Element_1406FE9D0* pFirst, Element_1406FE9D0* pLast, Element_1406FE9D0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1406FE9D0>::_Umove_if_noexcept(Element_1406FE9D0* pFirst, Element_1406FE9D0* pLast, Element_1406FE9D0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1406FE9D0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1406FE9D0>::_Change_array(Element_1406FE9D0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_1406FE9D0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1406FE9D0*& pLast = _Mypair._Myval2._Mylast;
    Element_1406FE9D0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Element_1406FE9D0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001406FE9D0
template Element_1406FE9D0* std::vector<Element_1406FE9D0>::_Emplace_reallocate<Element_1406FE9D0>(Element_1406FE9D0* const pWhere, Element_1406FE9D0&& tValue);
