// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and makes the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Vec3_14053EAC0
{
    float x;                         // 0x00
    float y;                         // 0x04
    float z;                         // 0x08

    Vec3_14053EAC0() {}
    Vec3_14053EAC0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
extern const Vec3_14053EAC0 g_tOrigin_14053EAC0;   // 0x00000001415752A0

static __forceinline Vec3_14053EAC0 Origin_14053EAC0() { return g_tOrigin_14053EAC0; }
struct Element_14053EAC0
{
    Vec3_14053EAC0 tField00;         // 0x00
    float fField0C;                  // 0x0C
    float fField10;                  // 0x10
    float fField14;                  // 0x14
    float fField18;                  // 0x18
    float fField1C;                  // 0x1C
    float aField20[3];               // 0x20
    int nField2C;                    // 0x2C
    float fField30;                  // 0x30
    int nField34;                    // 0x34
    int nField38;                    // 0x38
    bool bField3C;                   // 0x3C
    bool bField3D;                   // 0x3D
    union { struct { bool bField3E; bool bField3F; }; short nField3E; };
    unsigned int nField40;           // 0x40 (EnTT's null entity)
    int nField44;                    // 0x44
    Vec3_14053EAC0 tField48;         // 0x48

    Element_14053EAC0(Vec3_14053EAC0 t = g_tOrigin_14053EAC0) : tField00(Vec3_14053EAC0(0.0f, 0.0f, 0.0f)), fField0C(191.0f), fField10(191.0f), fField14(191.0f), fField18(191.0f), fField1C(1.0f), nField2C(-1), fField30(4.0f), nField34(-1), nField38(0), nField40(0xFFFFF), nField44(2), tField48(Vec3_14053EAC0(g_tOrigin_14053EAC0)) {}
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14053EAC0>
{
public:
    typedef Element_14053EAC0 value_type;
    allocator() {}
    Element_14053EAC0* allocate(size_t n) { return static_cast<Element_14053EAC0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14053EAC0), alignof(Element_14053EAC0))); }
    void deallocate(Element_14053EAC0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_14053EAC0* std::vector<Element_14053EAC0>::_Umove(Element_14053EAC0* pFirst, Element_14053EAC0* pLast, Element_14053EAC0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Element_14053EAC0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014053EAC0
template Element_14053EAC0* std::vector<Element_14053EAC0>::_Emplace_reallocate<>(Element_14053EAC0* const pWhere);
