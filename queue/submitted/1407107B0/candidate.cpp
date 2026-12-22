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

struct Element_1407107B0
{
    int aValues[21];
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1407107B0>
{
public:
    typedef Element_1407107B0 value_type;
    allocator() {}
    Element_1407107B0* allocate(size_t n) { return static_cast<Element_1407107B0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1407107B0), alignof(Element_1407107B0))); }
    void deallocate(Element_1407107B0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_1407107B0* std::vector<Element_1407107B0>::_Umove(Element_1407107B0* pFirst, Element_1407107B0* pLast, Element_1407107B0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Element_1407107B0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001407107B0
template Element_1407107B0* std::vector<Element_1407107B0>::_Emplace_reallocate<Element_1407107B0>(Element_1407107B0* const pWhere, Element_1407107B0&& tValue);
