// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <algorithm>
#include <initializer_list>
#include <limits>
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

struct Vec3_1408993D0
{
    float x, y, z;

    __forceinline void Fill(float f)
    {
        for (int i = 0; i < 3; ++i)
            (&x)[i] = f;
    }
};
template <class T> static __forceinline const T& Clamp(const T& t, const T& tLow, const T& tHigh)
{
    return t < tLow ? tLow : tHigh < t ? tHigh : t;
}
// Two numbers from 0 to 1, each packed into 16 bits.
struct Packed_1408993D0
{
    unsigned short a[2];

    __forceinline Packed_1408993D0(std::initializer_list<float> t)
    {
        const unsigned short nMax = (std::numeric_limits<unsigned short>::max)();
        const float fLow = 0.0f;
        for (int i = 0; i < 2; ++i)
            a[i] = (unsigned short)(int)(Clamp(t.begin()[i], fLow, 1.0f) * nMax);
    }
};

// A light: where it is, how strong and which colour.
struct Light_1408993D0
{
    Vec3_1408993D0 vPosition;                               // 0x00
    float fIntensity;                                       // 0x0C
    Vec3_1408993D0 vColor;                                  // 0x10
    float f1C;                                              // 0x1C

    __forceinline Light_1408993D0()
    {
        vPosition.Fill(0.0f);
        fIntensity = 191.0f;
        vColor.Fill(191.0f);
        f1C = 1.0f;
    }
};
// The component: a light and how it reaches its surroundings.
struct Component_1405383E0 : Light_1408993D0
{
    float f20 = 4.0f;                                       // 0x20
    Packed_1408993D0 t24{ 1.0f, 1.0f };                     // 0x24
    int n28 = -1;                                           // 0x28
    int n2C = 0;                                            // 0x2C
    unsigned int nTarget = 0xFFFFF;                         // 0x30, no entity
    int n34 = 1;                                            // 0x34

    __forceinline Component_1405383E0() {}
};
typedef Component_1405383E0 Element_1408993D0;
struct Element_140846BE0;
struct Vector_140846BE0
{
    void ChangeArray(Element_140846BE0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140846BE0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1408993D0>
{
public:
    typedef Element_1408993D0 value_type;
    allocator() {}
    Element_1408993D0* allocate(size_t n) { return static_cast<Element_1408993D0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_1408993D0), alignof(Element_1408993D0))); }
    void deallocate(Element_1408993D0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1408993D0* std::vector<Element_1408993D0>::_Umove(Element_1408993D0* pFirst, Element_1408993D0* pLast, Element_1408993D0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1408993D0>::_Umove_if_noexcept(Element_1408993D0* pFirst, Element_1408993D0* pLast, Element_1408993D0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1408993D0>::_Change_array(Element_1408993D0* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_140846BE0*)(this))->ChangeArray((Element_140846BE0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Element_1408993D0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001408993D0
template Element_1408993D0* std::vector<Element_1408993D0>::_Emplace_reallocate<>(Element_1408993D0* const pWhere);
