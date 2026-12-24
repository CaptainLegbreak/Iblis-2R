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

struct Array_140534850;
Array_140534850* sub_0000000140533F00(Array_140534850* pThis, Array_140534850* pOther);   // 0x0000000140533F00
struct alignas(16) Outer_14059C5A0
{
    void* aData[214];

    Outer_14059C5A0(const Outer_14059C5A0& tOther);   // 0x000000014059CB80
    Outer_14059C5A0(Outer_14059C5A0&& tOther) { sub_0000000140533F00((Array_140534850*)(this), (Array_140534850*)(&tOther)); }
    Outer_14059C5A0& operator=(Outer_14059C5A0&& tOther);
};

struct FullEntry_14059C2F0;
struct Vector_14059C2F0;
void sub_000000014059C2F0(Vector_14059C2F0*, FullEntry_14059C2F0*, unsigned long long, unsigned long long);   // 0x000000014059C2F0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Outer_14059C5A0>
{
public:
    typedef Outer_14059C5A0 value_type;
    allocator() {}
    Outer_14059C5A0* allocate(size_t n) { return static_cast<Outer_14059C5A0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Outer_14059C5A0), alignof(Outer_14059C5A0))); }
    void deallocate(Outer_14059C5A0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Outer_14059C5A0* std::vector<Outer_14059C5A0>::_Umove(Outer_14059C5A0* pFirst, Outer_14059C5A0* pLast, Outer_14059C5A0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Outer_14059C5A0>::_Umove_if_noexcept(Outer_14059C5A0* pFirst, Outer_14059C5A0* pLast, Outer_14059C5A0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Outer_14059C5A0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Outer_14059C5A0>::_Change_array(Outer_14059C5A0* const pNew, const size_t nSize, const size_t nCapacity) { sub_000000014059C2F0((Vector_14059C2F0*)(this), (FullEntry_14059C2F0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Outer_14059C5A0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014059C5A0
template Outer_14059C5A0* std::vector<Outer_14059C5A0>::_Emplace_reallocate<Outer_14059C5A0>(Outer_14059C5A0* const pWhere, Outer_14059C5A0&& tValue);
