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

struct Vec4_140634670 { float x, y, z, w; };
struct Component_140634670
{
    bool bField00 = false;           // 0x00
    float fField04 = 0.0f;           // 0x04
    float fField08 = -32.17405f;     // 0x08
    float fField0C = 0.0f;           // 0x0C
    Vec4_140634670 t10 = { 0.0f, 0.0f, 0.0f, 1.0f };   // 0x10
    Vec4_140634670 t20 = { 1.0f, 1.0f, 0.0f, 0.0f };   // 0x20
    Vec4_140634670 t30 = { 1.0f, 0.9f, 0.1f, 0.2f };   // 0x30
    Vec4_140634670 t40 = { 1.0f, 1.0f, 0.0f, 0.0f };   // 0x40
    float fField50 = 0.0f;           // 0x50
    float fField54 = 0.0f;           // 0x54
    float fField58 = 0.7f;           // 0x58
    bool bField5C = true;            // 0x5C
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140634670>
{
public:
    typedef Component_140634670 value_type;
    allocator() {}
    Component_140634670* allocate(size_t n) { return static_cast<Component_140634670*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140634670), alignof(Component_140634670))); }
    void deallocate(Component_140634670* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_140634670* std::vector<Component_140634670>::_Umove(Component_140634670* pFirst, Component_140634670* pLast, Component_140634670* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140634670>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014063D800
template Component_140634670* std::vector<Component_140634670>::_Emplace_reallocate<Component_140634670>(Component_140634670* const pWhere, Component_140634670&& tValue);
