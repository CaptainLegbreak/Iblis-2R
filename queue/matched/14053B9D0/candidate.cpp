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

struct Element_14053B9D0
{
    float fField00 = 1.0f;           // 0x00
    float fField04 = 1.0f;           // 0x04
    float fField08 = 1.0f;           // 0x08
    float fField0C = 0.0f;           // 0x0C
    float fField10 = 1.0f;           // 0x10
    float fField14 = 0.0f;           // 0x14
    float fField18 = 0.0f;           // 0x18
    float fField1C = 1.0f;           // 0x1C
    float fField20 = 0.0f;           // 0x20
    float fField24 = 0.0f;           // 0x24
    bool bField28 = false;           // 0x28
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14053B9D0>
{
public:
    typedef Element_14053B9D0 value_type;
    allocator() {}
    Element_14053B9D0* allocate(size_t n) { return static_cast<Element_14053B9D0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_14053B9D0), alignof(Element_14053B9D0))); }
    void deallocate(Element_14053B9D0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_14053B9D0* std::vector<Element_14053B9D0>::_Umove(Element_14053B9D0* pFirst, Element_14053B9D0* pLast, Element_14053B9D0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Element_14053B9D0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014053B9D0
template Element_14053B9D0* std::vector<Element_14053B9D0>::_Emplace_reallocate<>(Element_14053B9D0* const pWhere);
