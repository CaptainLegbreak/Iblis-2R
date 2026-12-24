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

#include <xmmintrin.h>
struct Vector4 { __m128 v;  };
struct Row2 { __m128 a, b; };
struct Vec3_140847660 { float x, y, z; };
extern Vec3_140847660 g_0000000141579DD0;   // 0x0000000141579DD0
struct alignas(16) Element_140847660
{
    char unk0x00[0x30];
    int n30;                                // 0x30
    int n34;                                // 0x34
    char unk0x38[0x40 - 0x38];
    int n40;                                // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    Vec3_140847660 tPos;                    // 0x4c
    char unk0x58[0x60 - 0x58];
    Element_140847660()
    {
        tPos = g_0000000141579DD0;
        n30 = 0xfffff;
        n34 = 1;
        n40 = 0x3fc00000;
        n44 = 1;
        n48 = 0;
    }
    Element_140847660(const Element_140847660& t) = default;
};

struct Element_140847660;
struct Vector_140847660;
void sub_0000000140847660(Vector_140847660*, Element_140847660*, unsigned long long, unsigned long long);   // 0x0000000140847660
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_140847660>
{
public:
    typedef Element_140847660 value_type;
    allocator() {}
    Element_140847660* allocate(size_t n) { return static_cast<Element_140847660*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_140847660), alignof(Element_140847660))); }
    void deallocate(Element_140847660* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_140847660* std::vector<Element_140847660>::_Umove(Element_140847660* pFirst, Element_140847660* pLast, Element_140847660* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_140847660>::_Umove_if_noexcept(Element_140847660* pFirst, Element_140847660* pLast, Element_140847660* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_140847660>::_Change_array(Element_140847660* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140847660((Vector_140847660*)(this), (Element_140847660*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Element_140847660>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140847660
template Element_140847660* std::vector<Element_140847660>::_Emplace_reallocate<>(Element_140847660* const pWhere);
