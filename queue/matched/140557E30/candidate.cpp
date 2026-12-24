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

struct Value_140557E30
{
    void* aData[5];

    Value_140557E30(const Value_140557E30& tOther);
    Value_140557E30(Value_140557E30&& tOther);
    Value_140557E30& operator=(Value_140557E30&& tOther);
};

struct Map_0000000140557D50;
void sub_0000000140557D50(void*, Map_0000000140557D50*, const Map_0000000140557D50*);   // 0x0000000140557D50
struct Value_140557E30;
Value_140557E30* sub_00000001405621B0(void*, Value_140557E30*, Value_140557E30*, Value_140557E30*);   // 0x00000001405621B0
struct Entry_140562110;
struct Vector_140562110;
void sub_0000000140562110(Vector_140562110*, Entry_140562110*, unsigned long long, unsigned long long);   // 0x0000000140562110
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Value_140557E30>
{
public:
    typedef Value_140557E30 value_type;
    allocator() {}
    Value_140557E30* allocate(size_t n) { return static_cast<Value_140557E30*>(sub_000000014066C7B0()->Allocate(n * sizeof(Value_140557E30), alignof(Value_140557E30))); }
    void deallocate(Value_140557E30* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Value_140557E30>>::construct<Value_140557E30, const Value_140557E30&>(std::allocator<Value_140557E30>& tAllocator, Value_140557E30* const pWhere, const Value_140557E30& tValue) { sub_0000000140557D50(nullptr, (Map_0000000140557D50*)(pWhere), (const Map_0000000140557D50*)(&tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Value_140557E30>>::construct<Value_140557E30, Value_140557E30&>(std::allocator<Value_140557E30>& tAllocator, Value_140557E30* const pWhere, Value_140557E30& tValue) { sub_0000000140557D50(nullptr, (Map_0000000140557D50*)(pWhere), (const Map_0000000140557D50*)(&tValue)); }
template<> __forceinline Value_140557E30* std::vector<Value_140557E30>::_Umove(Value_140557E30* pFirst, Value_140557E30* pLast, Value_140557E30* pTo) { return (Value_140557E30*)sub_00000001405621B0(nullptr, (Value_140557E30*)(pFirst), (Value_140557E30*)(pLast), (Value_140557E30*)(pTo)); }
template<> __forceinline void std::vector<Value_140557E30>::_Umove_if_noexcept(Value_140557E30* pFirst, Value_140557E30* pLast, Value_140557E30* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Value_140557E30>::_Change_array(Value_140557E30* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140562110((Vector_140562110*)(this), (Entry_140562110*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Value_140557E30>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140557E30
template Value_140557E30* std::vector<Value_140557E30>::_Emplace_reallocate<const Value_140557E30&>(Value_140557E30* const pWhere, const Value_140557E30& tValue);
