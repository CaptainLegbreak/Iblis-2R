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

#include <xmmintrin.h>
struct Vector4 { __m128 v;  };
struct Row2 { __m128 a, b; };
struct Vec3_1408B8B60 { float x, y, z; };
extern Vec3_1408B8B60 g_000000014165BB70;   // 0x000000014165BB70
struct alignas(16) Element_1408B8B60
{
    char unk0x00[0x30];
    int n30;                                // 0x30
    int n34;                                // 0x34
    char unk0x38[0x40 - 0x38];
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    Vec3_1408B8B60 tPos;                    // 0x4c
    char unk0x58[0x60 - 0x58];
    Element_1408B8B60()
    {
        tPos = g_000000014165BB70;
        n30 = 0xfffff;
        n34 = 1;
        n40 = 0x3fc00000;
        n44 = 1;
        n48 = 0;
    }
    Element_1408B8B60(const Element_1408B8B60& t) = default;
};

struct Element_1408B8B60;
struct Vector_1408B8B60;
void sub_00000001408B8B60(Vector_1408B8B60*, Element_1408B8B60*, unsigned long long, unsigned long long);   // 0x00000001408B8B60
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1408B8B60>
{
public:
    typedef Element_1408B8B60 value_type;
    allocator() {}
    Element_1408B8B60* allocate(size_t n) { return static_cast<Element_1408B8B60*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1408B8B60), alignof(Element_1408B8B60))); }
    void deallocate(Element_1408B8B60* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1408B8B60* std::vector<Element_1408B8B60>::_Umove(Element_1408B8B60* pFirst, Element_1408B8B60* pLast, Element_1408B8B60* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1408B8B60>::_Umove_if_noexcept(Element_1408B8B60* pFirst, Element_1408B8B60* pLast, Element_1408B8B60* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1408B8B60>::_Change_array(Element_1408B8B60* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001408B8B60((Vector_1408B8B60*)(this), (Element_1408B8B60*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Element_1408B8B60>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408B8B60
template Element_1408B8B60* std::vector<Element_1408B8B60>::_Emplace_reallocate<>(Element_1408B8B60* const pWhere);
