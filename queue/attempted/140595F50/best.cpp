// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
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

struct Item_140594D40;
// A small vector: room for 4 items inside it, on the heap when it grows past them.
struct SmallVector_140594D40
{
    Item_140594D40* pData;            // 0x00
    unsigned long long nCount;       // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bInside : 1;  // the storage inside the object is used
    char aStorage[0x40];            // 0x18

    SmallVector_140594D40() { pData = reinterpret_cast<Item_140594D40*>(aStorage); nCount = 0; nCapacity = 4; bInside = 1; }
    SmallVector_140594D40(const SmallVector_140594D40&);
};
// A pointer to an object and one to its reference counts.
struct Reference_140594D40
{
    void* pObject= nullptr;
    void* pCounts = nullptr;

    Reference_140594D40() {}
    Reference_140594D40(const Reference_140594D40&);
};
struct Component_140594D40
{
    SmallVector_140594D40 tItems;     // 0x00
    Reference_140594D40 tReference;   // 0x58

    Component_140594D40() = default;
    Component_140594D40(const Component_140594D40& tOther);
    Component_140594D40(Component_140594D40&& tOther);
    Component_140594D40& operator=(const Component_140594D40& tOther);
    Component_140594D40& operator=(Component_140594D40&& tOther);
    ~Component_140594D40();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140594D40>
{
public:
    typedef Component_140594D40 value_type;
    allocator() {}
    Component_140594D40* allocate(size_t n) { return static_cast<Component_140594D40*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140594D40), alignof(Component_140594D40))); }
    void deallocate(Component_140594D40* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> Component_140594D40* std::vector<Component_140594D40>::_Umove(Component_140594D40* pFirst, Component_140594D40* pLast, Component_140594D40* pTo);   // 0x0000000140562690
// iblis: differs the standard library's own name for it
template<> void std::vector<Component_140594D40>::_Change_array(Component_140594D40* const pNew, const size_t nSize, const size_t nCapacity);   // 0x0000000140562600
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_140594D40>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it
template<> template<> void std::_Normal_allocator_traits<std::allocator<Component_140594D40>>::construct<Component_140594D40, Component_140594D40&>(std::allocator<Component_140594D40>& tAllocator, Component_140594D40* const p, Component_140594D40& tOther);   // 0x00000001405599E0
// iblis: differs the standard library's own name for it
void sub_0000000140528B00(Component_140594D40* pFirst, Component_140594D40* pLast);   // 0x0000000140528B00
// The library's loop over a range of elements, which stands out of line in the original.
template<> __forceinline void std::_Destroy_range<std::allocator<Component_140594D40>>(Component_140594D40* pFirst, Component_140594D40* const pLast, std::allocator<Component_140594D40>&) noexcept
{
    sub_0000000140528B00(pFirst, pLast);
}

// 0x0000000140595F50
template Component_140594D40* std::vector<Component_140594D40>::_Emplace_reallocate<>(Component_140594D40* const pWhere);
