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

struct Vec4_1405C4D00 { float x, y, z, w; };
struct Component_1405C4D00
{
    bool bField00 = false;           // 0x00
    float fField04 = 0.0f;           // 0x04
    float fField08 = -32.17405f;     // 0x08
    float fField0C = 0.0f;           // 0x0C
    Vec4_1405C4D00 t10 = { 0.0f, 0.0f, 0.0f, 1.0f };   // 0x10
    Vec4_1405C4D00 t20 = { 1.0f, 1.0f, 0.0f, 0.0f };   // 0x20
    Vec4_1405C4D00 t30 = { 1.0f, 0.9f, 0.1f, 0.2f };   // 0x30
    Vec4_1405C4D00 t40 = { 1.0f, 1.0f, 0.0f, 0.0f };   // 0x40
    float fField50 = 0.0f;           // 0x50
    float fField54 = 0.0f;           // 0x54
    float fField58 = 0.7f;           // 0x58
    bool bField5C = true;            // 0x5C
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405C4D00>
{
public:
    typedef Component_1405C4D00 value_type;
    allocator() {}
    Component_1405C4D00* allocate(size_t n) { return static_cast<Component_1405C4D00*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1405C4D00), alignof(Component_1405C4D00))); }
    void deallocate(Component_1405C4D00* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_1405C4D00* std::vector<Component_1405C4D00>::_Umove(Component_1405C4D00* pFirst, Component_1405C4D00* pLast, Component_1405C4D00* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1405C4D00>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001405CDE90
template Component_1405C4D00* std::vector<Component_1405C4D00>::_Emplace_reallocate<Component_1405C4D00>(Component_1405C4D00* const pWhere, Component_1405C4D00&& tValue);
