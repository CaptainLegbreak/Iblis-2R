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

struct Pair { double x, y; };
struct Element_1405FD380
{
    Pair a, b, c;
    Element_1405FD380() {} Element_1405FD380(const Element_1405FD380&) = default;
};

struct Element_1405FD380;
struct Vector_1405FD380;
void sub_00000001405FD380(Vector_1405FD380*, Element_1405FD380*, unsigned long long, unsigned long long);   // 0x00000001405FD380
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1405FD380>
{
public:
    typedef Element_1405FD380 value_type;
    allocator() {}
    Element_1405FD380* allocate(size_t n) { return static_cast<Element_1405FD380*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1405FD380), alignof(Element_1405FD380))); }
    void deallocate(Element_1405FD380* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1405FD380* std::vector<Element_1405FD380>::_Umove(Element_1405FD380* pFirst, Element_1405FD380* pLast, Element_1405FD380* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1405FD380>::_Umove_if_noexcept(Element_1405FD380* pFirst, Element_1405FD380* pLast, Element_1405FD380* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1405FD380>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1405FD380>::_Change_array(Element_1405FD380* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405FD380((Vector_1405FD380*)(this), (Element_1405FD380*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Element_1405FD380>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405FD1B0
template Element_1405FD380* std::vector<Element_1405FD380>::_Emplace_reallocate<const Element_1405FD380&>(Element_1405FD380* const pWhere, const Element_1405FD380& tValue);
