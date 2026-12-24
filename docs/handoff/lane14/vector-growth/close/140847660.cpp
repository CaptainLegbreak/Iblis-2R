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

#include <xmmintrin.h>
struct Vector3 { float x, y, z; };
extern const Vector3 g_0000000141579DD0;   // 0x0000000141579DD0
struct Element_14054CCB0
{
    __m128 a, b, c;                          // 0x00
    unsigned int nEntity;       // 0x30
    int n34;
    char _pad38[8];
    float f40;                        // 0x40
    int n44;
    int n48;
    Vector3 tScale;    // 0x4C
    Element_14054CCB0() { tScale = g_0000000141579DD0; nEntity = 0xFFFFF; n34 = 1; f40 = 1.5f; n44 = 1; n48 = 0; }
    Element_14054CCB0(const Element_14054CCB0&) = default;
};

struct Element_14054CCB0;
struct Vector_14054CCB0;
void sub_000000014054CCB0(Vector_14054CCB0*, Element_14054CCB0*, unsigned long long, unsigned long long);   // 0x000000014054CCB0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14054CCB0>
{
public:
    typedef Element_14054CCB0 value_type;
    allocator() {}
    Element_14054CCB0* allocate(size_t n) { return static_cast<Element_14054CCB0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14054CCB0), alignof(Element_14054CCB0))); }
    void deallocate(Element_14054CCB0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_14054CCB0* std::vector<Element_14054CCB0>::_Umove(Element_14054CCB0* pFirst, Element_14054CCB0* pLast, Element_14054CCB0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_14054CCB0>::_Umove_if_noexcept(Element_14054CCB0* pFirst, Element_14054CCB0* pLast, Element_14054CCB0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_14054CCB0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_14054CCB0>::_Change_array(Element_14054CCB0* const pNew, const size_t nSize, const size_t nCapacity) { sub_000000014054CCB0((Vector_14054CCB0*)(this), (Element_14054CCB0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Element_14054CCB0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140847660
template<> template<> Element_14054CCB0* std::vector<Element_14054CCB0>::_Emplace_reallocate<>(Element_14054CCB0* const pWhere)
{
    Element_14054CCB0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_14054CCB0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_14054CCB0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_14054CCB0>>::construct(_Getal(), pNew + nWhere);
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
