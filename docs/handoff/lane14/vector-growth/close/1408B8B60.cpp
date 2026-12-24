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

#include <xmmintrin.h>
struct Vector3 { float x, y, z; };
extern const Vector3 g_000000014165BB70;   // 0x000000014165BB70
struct Element_1405BB780
{
    __m128 a, b, c;                          // 0x00
    unsigned int nEntity;       // 0x30
    int n34;
    char _pad38[8];
    float f40;                        // 0x40
    int n44;
    int n48;
    Vector3 tScale;    // 0x4C
    Element_1405BB780() { tScale = g_000000014165BB70; nEntity = 0xFFFFF; n34 = 1; f40 = 1.5f; n44 = 1; n48 = 0; }
    Element_1405BB780(const Element_1405BB780&) = default;
};

struct Element_1405BB780;
struct Vector_1405BB780;
void sub_00000001405BB780(Vector_1405BB780*, Element_1405BB780*, unsigned long long, unsigned long long);   // 0x00000001405BB780
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1405BB780>
{
public:
    typedef Element_1405BB780 value_type;
    allocator() {}
    Element_1405BB780* allocate(size_t n) { return static_cast<Element_1405BB780*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1405BB780), alignof(Element_1405BB780))); }
    void deallocate(Element_1405BB780* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1405BB780* std::vector<Element_1405BB780>::_Umove(Element_1405BB780* pFirst, Element_1405BB780* pLast, Element_1405BB780* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1405BB780>::_Umove_if_noexcept(Element_1405BB780* pFirst, Element_1405BB780* pLast, Element_1405BB780* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1405BB780>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1405BB780>::_Change_array(Element_1405BB780* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405BB780((Vector_1405BB780*)(this), (Element_1405BB780*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Element_1405BB780>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408B8B60
template<> template<> Element_1405BB780* std::vector<Element_1405BB780>::_Emplace_reallocate<>(Element_1405BB780* const pWhere)
{
    Element_1405BB780*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1405BB780*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_1405BB780* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_1405BB780>>::construct(_Getal(), pNew + nWhere);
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
