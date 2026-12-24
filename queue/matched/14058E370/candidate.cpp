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

struct Pair { double x, y; };
struct Element_14058E540
{
    Pair a, b, c;
    Element_14058E540() {} Element_14058E540(const Element_14058E540&) = default;
};

struct Element_14058E540;
struct Vector_14058E540;
void sub_000000014058E540(Vector_14058E540*, Element_14058E540*, unsigned long long, unsigned long long);   // 0x000000014058E540
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14058E540>
{
public:
    typedef Element_14058E540 value_type;
    allocator() {}
    Element_14058E540* allocate(size_t n) { return static_cast<Element_14058E540*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14058E540), alignof(Element_14058E540))); }
    void deallocate(Element_14058E540* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_14058E540* std::vector<Element_14058E540>::_Umove(Element_14058E540* pFirst, Element_14058E540* pLast, Element_14058E540* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_14058E540>::_Umove_if_noexcept(Element_14058E540* pFirst, Element_14058E540* pLast, Element_14058E540* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_14058E540>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_14058E540>::_Change_array(Element_14058E540* const pNew, const size_t nSize, const size_t nCapacity) { sub_000000014058E540((Vector_14058E540*)(this), (Element_14058E540*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Element_14058E540>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014058E370
template Element_14058E540* std::vector<Element_14058E540>::_Emplace_reallocate<const Element_14058E540&>(Element_14058E540* const pWhere, const Element_14058E540& tValue);
