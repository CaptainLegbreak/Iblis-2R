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

struct Array_1408BF750;
struct Array_1405A2E40;
void sub_00000001405A3640(Array_1405A2E40* pThis, Array_1405A2E40* pOther);   // 0x00000001405A3640
struct Array_1408BF750
{
    void* pFirst = nullptr;
    void* pLast = nullptr;
    void* pEnd = nullptr;

    Array_1408BF750(const Array_1408BF750& tOther) { sub_00000001405A3640((Array_1405A2E40*)this, (Array_1405A2E40*)&tOther); }
    Array_1408BF750(Array_1408BF750&& tOther);
    ~Array_1408BF750();
};
struct Pair_1408BF750
{
    Array_1408BF750 tFirst;                 // 0x00
    Array_1408BF750 tSecond;                // 0x18
};

struct Record_1408C1A50;
Record_1408C1A50* sub_00000001408C1A50(void*, Record_1408C1A50*, Record_1408C1A50*, Record_1408C1A50*);   // 0x00000001408C1A50
struct Element_00000001408B7FF0;
void sub_00000001408B7FF0(void*, const Element_00000001408B7FF0*, const Element_00000001408B7FF0*, Element_00000001408B7FF0*);   // 0x00000001408B7FF0
struct Pair_1405A25B0;
struct Vector_1408B7F50;
void sub_00000001408B7F50(Vector_1408B7F50*, Pair_1405A25B0*, unsigned long long, unsigned long long);   // 0x00000001408B7F50
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Pair_1408BF750>
{
public:
    typedef Pair_1408BF750 value_type;
    allocator() {}
    Pair_1408BF750* allocate(size_t n) { return static_cast<Pair_1408BF750*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Pair_1408BF750), alignof(Pair_1408BF750))); }
    void deallocate(Pair_1408BF750* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Pair_1408BF750* std::vector<Pair_1408BF750>::_Umove(Pair_1408BF750* pFirst, Pair_1408BF750* pLast, Pair_1408BF750* pTo) { return (Pair_1408BF750*)sub_00000001408C1A50((void*)(this), (Record_1408C1A50*)(pFirst), (Record_1408C1A50*)(pLast), (Record_1408C1A50*)(pTo)); }
template<> __forceinline void std::vector<Pair_1408BF750>::_Umove_if_noexcept(Pair_1408BF750* pFirst, Pair_1408BF750* pLast, Pair_1408BF750* pTo) { sub_00000001408B7FF0(nullptr, (const Element_00000001408B7FF0*)(pFirst), (const Element_00000001408B7FF0*)(pLast), (Element_00000001408B7FF0*)(pTo)); }
template<> __forceinline void std::vector<Pair_1408BF750>::_Change_array(Pair_1408BF750* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001408B7F50((Vector_1408B7F50*)(this), (Pair_1405A25B0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Pair_1408BF750>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408BF750
template Pair_1408BF750* std::vector<Pair_1408BF750>::_Emplace_reallocate<const Pair_1408BF750&>(Pair_1408BF750* const pWhere, const Pair_1408BF750& tValue);
