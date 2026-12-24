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

struct Element_1406A0AB0
{
    int aValues[21];
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1406A0AB0>
{
public:
    typedef Element_1406A0AB0 value_type;
    allocator() {}
    Element_1406A0AB0* allocate(size_t n) { return static_cast<Element_1406A0AB0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_1406A0AB0), alignof(Element_1406A0AB0))); }
    void deallocate(Element_1406A0AB0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_1406A0AB0* std::vector<Element_1406A0AB0>::_Umove(Element_1406A0AB0* pFirst, Element_1406A0AB0* pLast, Element_1406A0AB0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Element_1406A0AB0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001406A0AB0
template Element_1406A0AB0* std::vector<Element_1406A0AB0>::_Emplace_reallocate<Element_1406A0AB0>(Element_1406A0AB0* const pWhere, Element_1406A0AB0&& tValue);
