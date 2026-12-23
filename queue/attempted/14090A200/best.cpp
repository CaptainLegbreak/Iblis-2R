// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

// Eight bytes with a copy of their own; what they hold isn't known.
struct Value_14070E840
{
    unsigned long long nValue;       // 0x00

    Value_14070E840() = default;
    Value_14070E840(const Value_14070E840& tOther) : nValue(tOther.nValue) {}
};
struct Entry_14070E840
{
    float fField00;                  // 0x00
    Value_14070E840 tField08;        // 0x08
    Value_14070E840 tField10;        // 0x10

    Entry_14070E840() : fField00(0.0f), tField08{}, tField10{} {}
    Entry_14070E840(const Entry_14070E840& tOther) : fField00(tOther.fField00), tField08(tOther.tField08), tField10(tOther.tField10) {}
};
struct Component_14070E840
{
    Entry_14070E840 tFirst;          // 0x00
    Entry_14070E840 tSecond;         // 0x18
    Entry_14070E840 tThird;          // 0x30
    Entry_14070E840 tFourth;         // 0x48
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14070E840>
{
public:
    typedef Component_14070E840 value_type;
    allocator() {}
    Component_14070E840* allocate(size_t n) { return static_cast<Component_14070E840*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_14070E840), alignof(Component_14070E840))); }
    void deallocate(Component_14070E840* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> Component_14070E840* std::vector<Component_14070E840>::_Umove(Component_14070E840* pFirst, Component_14070E840* pLast, Component_14070E840* pTo);   // 0x00000001406FEF90
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_14070E840>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014090A200
template Component_14070E840* std::vector<Component_14070E840>::_Emplace_reallocate<Component_14070E840>(Component_14070E840* const pWhere, Component_14070E840&& tValue);
// attempt 2
