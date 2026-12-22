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

struct Vec3_140899CB0 { float x, y, z; };
struct Vec4_140899CB0 { float x, y, z, w; };
// a value that may be missing
struct OptionalVec4_140899CB0
{
    union
    {
        char cEmpty;
        Vec4_140899CB0 tValue;       // 0x00
    };
    bool bHasValue;                  // 0x10

    OptionalVec4_140899CB0() : bHasValue(false) {}
    OptionalVec4_140899CB0(OptionalVec4_140899CB0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    ~OptionalVec4_140899CB0() { bHasValue = false; }
    OptionalVec4_140899CB0& operator=(OptionalVec4_140899CB0&& o)
    {
        bHasValue = o.bHasValue;
        if (bHasValue)
            tValue = o.tValue;
        return *this;
    }
};
struct alignas(16) Component_140899CB0
{
    float fField00 = 0.0f;           // 0x00
    Vec3_140899CB0 tField04 = {};    // 0x04
    OptionalVec4_140899CB0 tField10; // 0x10
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140899CB0>
{
public:
    typedef Component_140899CB0 value_type;
    allocator() {}
    Component_140899CB0* allocate(size_t n) { return static_cast<Component_140899CB0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140899CB0), alignof(Component_140899CB0))); }
    void deallocate(Component_140899CB0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_140899CB0* std::vector<Component_140899CB0>::_Umove(Component_140899CB0* pFirst, Component_140899CB0* pLast, Component_140899CB0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140899CB0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408C3E20
template Component_140899CB0* std::vector<Component_140899CB0>::_Emplace_reallocate<Component_140899CB0>(Component_140899CB0* const pWhere, Component_140899CB0&& tValue);
