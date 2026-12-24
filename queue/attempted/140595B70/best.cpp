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

struct Item_1405948A0;
// A small vector: room for 4 items inside it, on the heap when it grows past them.
struct SmallVector_1405948A0
{
    Item_1405948A0* pData;            // 0x00
    unsigned long long nCount;       // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bInside : 1;  // the storage inside the object is used
    char aStorage[0x300];            // 0x18

    SmallVector_1405948A0() { pData = nullptr; nCount = 0; nCapacity = 0; bInside = 0; pData = reinterpret_cast<Item_1405948A0*>(aStorage); nCapacity = 4; bInside = 1; }
    SmallVector_1405948A0(const SmallVector_1405948A0&);
};
// A pointer to an object and one to its reference counts.
struct Reference_1405948A0
{
    void* pObject;
    void* pCounts;

    Reference_1405948A0() { pObject = nullptr; pCounts = nullptr; }
    Reference_1405948A0(const Reference_1405948A0&);
};
struct Component_1405948A0
{
    SmallVector_1405948A0 tItems;     // 0x00
    Reference_1405948A0 tReference;   // 0x318

    Component_1405948A0() = default;
    Component_1405948A0(const Component_1405948A0& tOther);
    Component_1405948A0(Component_1405948A0&& tOther);
    Component_1405948A0& operator=(const Component_1405948A0& tOther);
    Component_1405948A0& operator=(Component_1405948A0&& tOther);
    ~Component_1405948A0();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405948A0>
{
public:
    typedef Component_1405948A0 value_type;
    allocator() {}
    Component_1405948A0* allocate(size_t n) { return static_cast<Component_1405948A0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1405948A0), alignof(Component_1405948A0))); }
    void deallocate(Component_1405948A0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> Component_1405948A0* std::vector<Component_1405948A0>::_Umove(Component_1405948A0* pFirst, Component_1405948A0* pLast, Component_1405948A0* pTo);   // 0x0000000140562520
// iblis: differs the standard library's own name for it
template<> void std::vector<Component_1405948A0>::_Umove_if_noexcept(Component_1405948A0* pFirst, Component_1405948A0* pLast, Component_1405948A0* pTo);   // 0x0000000140562480
// iblis: differs the standard library's own name for it
template<> void std::vector<Component_1405948A0>::_Change_array(Component_1405948A0* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001405623F0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_1405948A0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140595B70
template Component_1405948A0* std::vector<Component_1405948A0>::_Emplace_reallocate<>(Component_1405948A0* const pWhere);
