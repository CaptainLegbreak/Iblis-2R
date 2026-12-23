// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Vec3_1406361F0 { float x, y, z; };
extern const Vec3_1406361F0 g_0000000141658B50;   // 0x0000000141658B50
struct Component_1406361F0
{
    bool bField00 = false;           // 0x00
    float fField04 = 1.0f;           // 0x04
    bool bField08 = true;            // 0x08
    Vec3_1406361F0 tField0C = g_0000000141658B50;   // 0x0C
    float fField18 = 10.0f;          // 0x18
    float fField1C = 0.0f;           // 0x1C
    float fField20 = 10.0f;          // 0x20
    float fField24 = 1.0f;           // 0x24
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1406361F0>
{
public:
    typedef Component_1406361F0 value_type;
    allocator() {}
    Component_1406361F0* allocate(size_t n) { return static_cast<Component_1406361F0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1406361F0), alignof(Component_1406361F0))); }
    void deallocate(Component_1406361F0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_1406361F0* std::vector<Component_1406361F0>::_Umove(Component_1406361F0* pFirst, Component_1406361F0* pLast, Component_1406361F0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1406361F0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014090AD20
template Component_1406361F0* std::vector<Component_1406361F0>::_Emplace_reallocate<Component_1406361F0>(Component_1406361F0* const pWhere, Component_1406361F0&& tValue);
// attempt 2
