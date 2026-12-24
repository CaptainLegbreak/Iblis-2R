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

struct Vec3_1408288B0 { float x, y, z; };
struct Vec4_1408288B0 { float x, y, z, w; };
// a value that may be missing
struct OptionalVec4_1408288B0
{
    union
    {
        char cEmpty;
        Vec4_1408288B0 tValue;       // 0x00
    };
    bool bHasValue;                  // 0x10

    OptionalVec4_1408288B0() : bHasValue(false) {}
    OptionalVec4_1408288B0(OptionalVec4_1408288B0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    ~OptionalVec4_1408288B0() { bHasValue = false; }
    OptionalVec4_1408288B0& operator=(OptionalVec4_1408288B0&& o)
    {
        bHasValue = o.bHasValue;
        if (bHasValue)
            tValue = o.tValue;
        return *this;
    }
};
struct alignas(16) Component_1408288B0
{
    float fField00 = 0.0f;           // 0x00
    Vec3_1408288B0 tField04 = {};    // 0x04
    OptionalVec4_1408288B0 tField10; // 0x10
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1408288B0>
{
public:
    typedef Component_1408288B0 value_type;
    allocator() {}
    Component_1408288B0* allocate(size_t n) { return static_cast<Component_1408288B0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1408288B0), alignof(Component_1408288B0))); }
    void deallocate(Component_1408288B0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_1408288B0* std::vector<Component_1408288B0>::_Umove(Component_1408288B0* pFirst, Component_1408288B0* pLast, Component_1408288B0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1408288B0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140852920
template Component_1408288B0* std::vector<Component_1408288B0>::_Emplace_reallocate<Component_1408288B0>(Component_1408288B0* const pWhere, Component_1408288B0&& tValue);
