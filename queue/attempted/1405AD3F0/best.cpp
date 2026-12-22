// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and makes the new element in place.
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

struct Vec3_1405AD3F0
{
    float x;                         // 0x00
    float y;                         // 0x04
    float z;                         // 0x08

    Vec3_1405AD3F0() {}
    Vec3_1405AD3F0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
extern const Vec3_1405AD3F0 g_tOrigin_1405AD3F0;   // 0x0000000141651040

static __forceinline Vec3_1405AD3F0 Origin_1405AD3F0() { return g_tOrigin_1405AD3F0; }
struct Element_1405AD3F0
{
    Vec3_1405AD3F0 tField00;         // 0x00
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
    Vec3_1405AD3F0 tField48;         // 0x48

    Element_1405AD3F0(Vec3_1405AD3F0 t = g_tOrigin_1405AD3F0) : tField00(Vec3_1405AD3F0(0.0f, 0.0f, 0.0f)), fField0C(191.0f), fField10(191.0f), fField14(191.0f), fField18(191.0f), fField1C(1.0f), nField2C(-1), fField30(4.0f), nField34(-1), nField38(0), nField40(0xFFFFF), nField44(2), tField48(Vec3_1405AD3F0(g_tOrigin_1405AD3F0)) {}
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1405AD3F0>
{
public:
    typedef Element_1405AD3F0 value_type;
    allocator() {}
    Element_1405AD3F0* allocate(size_t n) { return static_cast<Element_1405AD3F0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1405AD3F0), alignof(Element_1405AD3F0))); }
    void deallocate(Element_1405AD3F0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_1405AD3F0* std::vector<Element_1405AD3F0>::_Umove(Element_1405AD3F0* pFirst, Element_1405AD3F0* pLast, Element_1405AD3F0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Element_1405AD3F0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405AD3F0
template Element_1405AD3F0* std::vector<Element_1405AD3F0>::_Emplace_reallocate<>(Element_1405AD3F0* const pWhere);
