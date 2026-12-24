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
struct Element_14054CCB0
{
    Vector4 a, b, c, d, e, f;
    Element_14054CCB0() {} Element_14054CCB0(const Element_14054CCB0& t) = default;
};

struct Element_14054CCB0;
struct Vector_14054CCB0;
void sub_000000014054CCB0(Vector_14054CCB0*, Element_14054CCB0*, unsigned long long, unsigned long long);   // 0x000000014054CCB0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14054CCB0>
{
public:
    typedef Element_14054CCB0 value_type;
    allocator() {}
    Element_14054CCB0* allocate(size_t n) { return static_cast<Element_14054CCB0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14054CCB0), alignof(Element_14054CCB0))); }
    void deallocate(Element_14054CCB0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_14054CCB0* std::vector<Element_14054CCB0>::_Umove(Element_14054CCB0* pFirst, Element_14054CCB0* pLast, Element_14054CCB0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_14054CCB0>::_Umove_if_noexcept(Element_14054CCB0* pFirst, Element_14054CCB0* pLast, Element_14054CCB0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_14054CCB0>::_Change_array(Element_14054CCB0* const pNew, const size_t nSize, const size_t nCapacity) { sub_000000014054CCB0((Vector_14054CCB0*)(this), (Element_14054CCB0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Element_14054CCB0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140548110
template Element_14054CCB0* std::vector<Element_14054CCB0>::_Emplace_reallocate<const Element_14054CCB0&>(Element_14054CCB0* const pWhere, const Element_14054CCB0& tValue);
