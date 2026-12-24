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

struct Element_140547080
{
    int aValues[9];
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_140547080>
{
public:
    typedef Element_140547080 value_type;
    allocator() {}
    Element_140547080* allocate(size_t n) { return static_cast<Element_140547080*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_140547080), alignof(Element_140547080))); }
    void deallocate(Element_140547080* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_140547080* std::vector<Element_140547080>::_Umove(Element_140547080* pFirst, Element_140547080* pLast, Element_140547080* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Element_140547080>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140547080
template Element_140547080* std::vector<Element_140547080>::_Emplace_reallocate<Element_140547080>(Element_140547080* const pWhere, Element_140547080&& tValue);
