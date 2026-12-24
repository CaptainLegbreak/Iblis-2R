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

struct Component_140684220
{
    int nField00 = 0;                // 0x00
    int nField04 = 0;                // 0x04
    unsigned int nField08 = 0xFFFFF; // 0x08 (EnTT's null entity)
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140684220>
{
public:
    typedef Component_140684220 value_type;
    allocator() {}
    Component_140684220* allocate(size_t n) { return static_cast<Component_140684220*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140684220), alignof(Component_140684220))); }
    void deallocate(Component_140684220* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_140684220* std::vector<Component_140684220>::_Umove(Component_140684220* pFirst, Component_140684220* pLast, Component_140684220* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140684220>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014068C230
template Component_140684220* std::vector<Component_140684220>::_Emplace_reallocate<Component_140684220>(Component_140684220* const pWhere, Component_140684220&& tValue);
