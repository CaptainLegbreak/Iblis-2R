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

struct Value_1405C69E0
{
    void* aData[5];

    Value_1405C69E0(const Value_1405C69E0& tOther);
    Value_1405C69E0(Value_1405C69E0&& tOther);
    Value_1405C69E0& operator=(Value_1405C69E0&& tOther);
};

struct Map_00000001405C6900;
void sub_00000001405C6900(void*, Map_00000001405C6900*, const Map_00000001405C6900*);   // 0x00000001405C6900
struct Value_1405C69E0;
Value_1405C69E0* sub_00000001405D0D60(void*, Value_1405C69E0*, Value_1405C69E0*, Value_1405C69E0*);   // 0x00000001405D0D60
struct Entry_1405D0CC0;
struct Vector_1405D0CC0;
void sub_00000001405D0CC0(Vector_1405D0CC0*, Entry_1405D0CC0*, unsigned long long, unsigned long long);   // 0x00000001405D0CC0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Value_1405C69E0>
{
public:
    typedef Value_1405C69E0 value_type;
    allocator() {}
    Value_1405C69E0* allocate(size_t n) { return static_cast<Value_1405C69E0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Value_1405C69E0), alignof(Value_1405C69E0))); }
    void deallocate(Value_1405C69E0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Value_1405C69E0>>::construct<Value_1405C69E0, const Value_1405C69E0&>(std::allocator<Value_1405C69E0>& tAllocator, Value_1405C69E0* const pWhere, const Value_1405C69E0& tValue) { sub_00000001405C6900(nullptr, (Map_00000001405C6900*)(pWhere), (const Map_00000001405C6900*)(&tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Value_1405C69E0>>::construct<Value_1405C69E0, Value_1405C69E0&>(std::allocator<Value_1405C69E0>& tAllocator, Value_1405C69E0* const pWhere, Value_1405C69E0& tValue) { sub_00000001405C6900(nullptr, (Map_00000001405C6900*)(pWhere), (const Map_00000001405C6900*)(&tValue)); }
template<> __forceinline Value_1405C69E0* std::vector<Value_1405C69E0>::_Umove(Value_1405C69E0* pFirst, Value_1405C69E0* pLast, Value_1405C69E0* pTo) { return (Value_1405C69E0*)sub_00000001405D0D60(nullptr, (Value_1405C69E0*)(pFirst), (Value_1405C69E0*)(pLast), (Value_1405C69E0*)(pTo)); }
template<> __forceinline void std::vector<Value_1405C69E0>::_Umove_if_noexcept(Value_1405C69E0* pFirst, Value_1405C69E0* pLast, Value_1405C69E0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Value_1405C69E0>::_Change_array(Value_1405C69E0* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405D0CC0((Vector_1405D0CC0*)(this), (Entry_1405D0CC0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Value_1405C69E0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405C69E0
template Value_1405C69E0* std::vector<Value_1405C69E0>::_Emplace_reallocate<const Value_1405C69E0&>(Value_1405C69E0* const pWhere, const Value_1405C69E0& tValue);
