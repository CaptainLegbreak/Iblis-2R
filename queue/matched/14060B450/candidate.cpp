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

struct Array_1405A3180;
Array_1405A3180* sub_00000001405A2830(Array_1405A3180* pThis, Array_1405A3180* pOther);   // 0x00000001405A2830
struct alignas(16) Outer_14060B450
{
    void* aData[214];

    Outer_14060B450(const Outer_14060B450& tOther);   // 0x000000014060BAC0
    Outer_14060B450(Outer_14060B450&& tOther) { sub_00000001405A2830((Array_1405A3180*)(this), (Array_1405A3180*)(&tOther)); }
    Outer_14060B450& operator=(Outer_14060B450&& tOther);
};

struct FullEntry_14060B1A0;
struct Vector_14060B1A0;
void sub_000000014060B1A0(Vector_14060B1A0*, FullEntry_14060B1A0*, unsigned long long, unsigned long long);   // 0x000000014060B1A0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Outer_14060B450>
{
public:
    typedef Outer_14060B450 value_type;
    allocator() {}
    Outer_14060B450* allocate(size_t n) { return static_cast<Outer_14060B450*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Outer_14060B450), alignof(Outer_14060B450))); }
    void deallocate(Outer_14060B450* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Outer_14060B450* std::vector<Outer_14060B450>::_Umove(Outer_14060B450* pFirst, Outer_14060B450* pLast, Outer_14060B450* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Outer_14060B450>::_Umove_if_noexcept(Outer_14060B450* pFirst, Outer_14060B450* pLast, Outer_14060B450* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Outer_14060B450>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Outer_14060B450>::_Change_array(Outer_14060B450* const pNew, const size_t nSize, const size_t nCapacity) { sub_000000014060B1A0((Vector_14060B1A0*)(this), (FullEntry_14060B1A0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Outer_14060B450>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014060B450
template Outer_14060B450* std::vector<Outer_14060B450>::_Emplace_reallocate<Outer_14060B450>(Outer_14060B450* const pWhere, Outer_14060B450&& tValue);
