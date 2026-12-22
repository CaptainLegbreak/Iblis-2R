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

struct Component_1406F3E50
{
    int nField00 = 0;                // 0x00
    int nField04 = 0;                // 0x04
    unsigned int nField08 = 0xFFFFF; // 0x08 (EnTT's null entity)
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1406F3E50>
{
public:
    typedef Component_1406F3E50 value_type;
    allocator() {}
    Component_1406F3E50* allocate(size_t n) { return static_cast<Component_1406F3E50*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1406F3E50), alignof(Component_1406F3E50))); }
    void deallocate(Component_1406F3E50* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_1406F3E50* std::vector<Component_1406F3E50>::_Umove(Component_1406F3E50* pFirst, Component_1406F3E50* pLast, Component_1406F3E50* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1406F3E50>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001406FBE60
template Component_1406F3E50* std::vector<Component_1406F3E50>::_Emplace_reallocate<Component_1406F3E50>(Component_1406F3E50* const pWhere, Component_1406F3E50&& tValue);
