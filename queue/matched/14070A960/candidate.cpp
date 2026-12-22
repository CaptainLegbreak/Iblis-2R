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

struct alignas(16) Element_14070A960
{
    float aValues[12] = {};
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14070A960>
{
public:
    typedef Element_14070A960 value_type;
    allocator() {}
    Element_14070A960* allocate(size_t n) { return static_cast<Element_14070A960*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_14070A960), alignof(Element_14070A960))); }
    void deallocate(Element_14070A960* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_14070A960* std::vector<Element_14070A960>::_Umove(Element_14070A960* pFirst, Element_14070A960* pLast, Element_14070A960* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Element_14070A960>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014070A960
template Element_14070A960* std::vector<Element_14070A960>::_Emplace_reallocate<Element_14070A960>(Element_14070A960* const pWhere, Element_14070A960&& tValue);
