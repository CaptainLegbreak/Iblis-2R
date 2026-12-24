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

struct Vec3_1405C6880 { float x, y, z; };
extern const Vec3_1405C6880 g_0000000141576DC0;   // 0x0000000141576DC0
struct Component_1405C6880
{
    bool bField00 = false;           // 0x00
    float fField04 = 1.0f;           // 0x04
    bool bField08 = true;            // 0x08
    Vec3_1405C6880 tField0C = g_0000000141576DC0;   // 0x0C
    float fField18 = 10.0f;          // 0x18
    float fField1C = 0.0f;           // 0x1C
    float fField20 = 10.0f;          // 0x20
    float fField24 = 1.0f;           // 0x24
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405C6880>
{
public:
    typedef Component_1405C6880 value_type;
    allocator() {}
    Component_1405C6880* allocate(size_t n) { return static_cast<Component_1405C6880*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1405C6880), alignof(Component_1405C6880))); }
    void deallocate(Component_1405C6880* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_1405C6880* std::vector<Component_1405C6880>::_Umove(Component_1405C6880* pFirst, Component_1405C6880* pLast, Component_1405C6880* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1405C6880>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140899700
template Component_1405C6880* std::vector<Component_1405C6880>::_Emplace_reallocate<Component_1405C6880>(Component_1405C6880* const pWhere, Component_1405C6880&& tValue);
// attempt 2
