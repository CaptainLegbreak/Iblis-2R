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

struct Element_140858110
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_140858110>
{
public:
    typedef Element_140858110 value_type;
    allocator() {}
    Element_140858110* allocate(size_t n) { return static_cast<Element_140858110*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_140858110), alignof(Element_140858110))); }
    void deallocate(Element_140858110* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_140858110* std::vector<Element_140858110>::_Umove(Element_140858110* pFirst, Element_140858110* pLast, Element_140858110* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> void std::vector<Element_140858110>::_Change_array(Element_140858110* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001408463D0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Element_140858110>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140858110
template Element_140858110* std::vector<Element_140858110>::_Emplace_reallocate<const Element_140858110&>(Element_140858110* const pWhere, const Element_140858110& tValue);
