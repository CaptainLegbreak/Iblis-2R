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

struct Element_1408C9610
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1408C9610>
{
public:
    typedef Element_1408C9610 value_type;
    allocator() {}
    Element_1408C9610* allocate(size_t n) { return static_cast<Element_1408C9610*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1408C9610), alignof(Element_1408C9610))); }
    void deallocate(Element_1408C9610* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_1408C9610* std::vector<Element_1408C9610>::_Umove(Element_1408C9610* pFirst, Element_1408C9610* pLast, Element_1408C9610* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> void std::vector<Element_1408C9610>::_Change_array(Element_1408C9610* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001408B7850
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Element_1408C9610>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408C9610
template Element_1408C9610* std::vector<Element_1408C9610>::_Emplace_reallocate<const Element_1408C9610&>(Element_1408C9610* const pWhere, const Element_1408C9610& tValue);
