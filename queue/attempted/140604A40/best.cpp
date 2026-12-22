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

struct Item_140603770;
// A small vector: room for 4 items inside it, on the heap when it grows past them.
struct SmallVector_140603770
{
    Item_140603770* pData;            // 0x00
    unsigned long long nCount;       // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bInside : 1;  // the storage inside the object is used
    char aStorage[0x300];            // 0x18

    SmallVector_140603770() { pData = nullptr; nCount = 0; nCapacity = 0; bInside = 0; pData = reinterpret_cast<Item_140603770*>(aStorage); nCapacity = 4; bInside = 1; }
    SmallVector_140603770(const SmallVector_140603770&);
};
// A pointer to an object and one to its reference counts.
struct Reference_140603770
{
    void* pObject;
    void* pCounts;

    Reference_140603770() { pObject = nullptr; pCounts = nullptr; }
    Reference_140603770(const Reference_140603770&);
};
struct Component_140603770
{
    SmallVector_140603770 tItems;     // 0x00
    Reference_140603770 tReference;   // 0x318

    Component_140603770() = default;
    Component_140603770(const Component_140603770& tOther);
    Component_140603770(Component_140603770&& tOther);
    Component_140603770& operator=(const Component_140603770& tOther);
    Component_140603770& operator=(Component_140603770&& tOther);
    ~Component_140603770();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140603770>
{
public:
    typedef Component_140603770 value_type;
    allocator() {}
    Component_140603770* allocate(size_t n) { return static_cast<Component_140603770*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140603770), alignof(Component_140603770))); }
    void deallocate(Component_140603770* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> Component_140603770* std::vector<Component_140603770>::_Umove(Component_140603770* pFirst, Component_140603770* pLast, Component_140603770* pTo);   // 0x00000001405D10D0
// iblis: differs the standard library's own name for it
template<> void std::vector<Component_140603770>::_Umove_if_noexcept(Component_140603770* pFirst, Component_140603770* pLast, Component_140603770* pTo);   // 0x00000001405D1030
// iblis: differs the standard library's own name for it
template<> void std::vector<Component_140603770>::_Change_array(Component_140603770* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001405D0FA0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_140603770>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x0000000140604A40
template Component_140603770* std::vector<Component_140603770>::_Emplace_reallocate<>(Component_140603770* const pWhere);
