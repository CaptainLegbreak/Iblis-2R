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

#include <xmmintrin.h>
struct Vector4 { __m128 v;  };
struct Row2 { __m128 a, b; };
struct Element_1405BB780
{
    Vector4 a, b, c, d, e, f;
    Element_1405BB780() {} Element_1405BB780(const Element_1405BB780& t) = default;
};

struct Element_1405BB780;
struct Vector_1405BB780;
void sub_00000001405BB780(Vector_1405BB780*, Element_1405BB780*, unsigned long long, unsigned long long);   // 0x00000001405BB780
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1405BB780>
{
public:
    typedef Element_1405BB780 value_type;
    allocator() {}
    Element_1405BB780* allocate(size_t n) { return static_cast<Element_1405BB780*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1405BB780), alignof(Element_1405BB780))); }
    void deallocate(Element_1405BB780* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1405BB780* std::vector<Element_1405BB780>::_Umove(Element_1405BB780* pFirst, Element_1405BB780* pLast, Element_1405BB780* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1405BB780>::_Umove_if_noexcept(Element_1405BB780* pFirst, Element_1405BB780* pLast, Element_1405BB780* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1405BB780>::_Change_array(Element_1405BB780* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405BB780((Vector_1405BB780*)(this), (Element_1405BB780*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Element_1405BB780>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405B6BE0
template Element_1405BB780* std::vector<Element_1405BB780>::_Emplace_reallocate<const Element_1405BB780&>(Element_1405BB780* const pWhere, const Element_1405BB780& tValue);
