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

struct Item_140603C10;
// A small vector: room for 4 items inside it, on the heap when it grows past them.
struct SmallVector_140603C10
{
    Item_140603C10* pData;            // 0x00
    unsigned long long nCount;       // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bInside : 1;  // the storage inside the object is used
    char aStorage[0x40];            // 0x18

    SmallVector_140603C10() { pData = reinterpret_cast<Item_140603C10*>(aStorage); nCount = 0; nCapacity = 4; bInside = 1; }
    SmallVector_140603C10(const SmallVector_140603C10&);
};
// A pointer to an object and one to its reference counts.
struct Reference_140603C10
{
    void* pObject= nullptr;
    void* pCounts = nullptr;

    Reference_140603C10() {}
    Reference_140603C10(const Reference_140603C10&);
};
struct Component_140603C10
{
    SmallVector_140603C10 tItems;     // 0x00
    Reference_140603C10 tReference;   // 0x58

    Component_140603C10() = default;
    Component_140603C10(const Component_140603C10& tOther);
    Component_140603C10(Component_140603C10&& tOther);
    Component_140603C10& operator=(const Component_140603C10& tOther);
    Component_140603C10& operator=(Component_140603C10&& tOther);
    ~Component_140603C10();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140603C10>
{
public:
    typedef Component_140603C10 value_type;
    allocator() {}
    Component_140603C10* allocate(size_t n) { return static_cast<Component_140603C10*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140603C10), alignof(Component_140603C10))); }
    void deallocate(Component_140603C10* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> Component_140603C10* std::vector<Component_140603C10>::_Umove(Component_140603C10* pFirst, Component_140603C10* pLast, Component_140603C10* pTo);   // 0x00000001405D1240
// iblis: differs the standard library's own name for it
template<> void std::vector<Component_140603C10>::_Change_array(Component_140603C10* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001405D11B0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_140603C10>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it
template<> template<> void std::_Normal_allocator_traits<std::allocator<Component_140603C10>>::construct<Component_140603C10, Component_140603C10&>(std::allocator<Component_140603C10>& tAllocator, Component_140603C10* const p, Component_140603C10& tOther);   // 0x00000001405C8590
// iblis: differs the standard library's own name for it
void sub_0000000140597430(Component_140603C10* pFirst, Component_140603C10* pLast);   // 0x0000000140597430
// The library's loop over a range of elements, which stands out of line in the original.
template<> __forceinline void std::_Destroy_range<std::allocator<Component_140603C10>>(Component_140603C10* pFirst, Component_140603C10* const pLast, std::allocator<Component_140603C10>&) noexcept
{
    sub_0000000140597430(pFirst, pLast);
}

// 0x0000000140604E20
template Component_140603C10* std::vector<Component_140603C10>::_Emplace_reallocate<>(Component_140603C10* const pWhere);
