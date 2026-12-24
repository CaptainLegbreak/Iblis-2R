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

struct Entry_14068CB90;
struct Object_140172A50;
struct Object_0000000140172AC0;
Entry_14068CB90* sub_000000014068CB90(Entry_14068CB90* pThis, const Entry_14068CB90* pOther);   // 0x000000014068CB90
Object_140172A50* sub_0000000140172A50(Object_140172A50* pThis, Object_140172A50* pOther);   // 0x0000000140172A50
void sub_0000000140172AC0(Object_0000000140172AC0* pThis);   // 0x0000000140172AC0

// A record with a shared reference and a string: it moves, copies and goes away through functions of its own.
struct Record_14068EFA0
{
    void* aData[16];

    Record_14068EFA0(const Record_14068EFA0& tOther) { sub_000000014068CB90(reinterpret_cast<Entry_14068CB90*>(this), reinterpret_cast<const Entry_14068CB90*>(&tOther)); }
    Record_14068EFA0(Record_14068EFA0&& tOther) { sub_0000000140172A50(reinterpret_cast<Object_140172A50*>(this), reinterpret_cast<Object_140172A50*>(&tOther)); }
    ~Record_14068EFA0() { sub_0000000140172AC0(reinterpret_cast<Object_0000000140172AC0*>(this)); }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14068EFA0>
{
public:
    typedef Record_14068EFA0 value_type;
    allocator() {}
    Record_14068EFA0* allocate(size_t n) { return static_cast<Record_14068EFA0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_14068EFA0), alignof(Record_14068EFA0))); }
    void deallocate(Record_14068EFA0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_14068EFA0* std::vector<Record_14068EFA0>::_Umove(Record_14068EFA0* pFirst, Record_14068EFA0* pLast, Record_14068EFA0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_14068EFA0>::_Umove_if_noexcept(Record_14068EFA0* pFirst, Record_14068EFA0* pLast, Record_14068EFA0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_14068EFA0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_14068EFA0>::_Change_array(Record_14068EFA0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14068EFA0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14068EFA0*& pLast = _Mypair._Myval2._Mylast;
    Record_14068EFA0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> __forceinline void std::_Destroy_range<std::allocator<Record_14068EFA0>>(Record_14068EFA0* pFirst, Record_14068EFA0* const pLast, std::allocator<Record_14068EFA0>& tAllocator)
{
    for (; pFirst != pLast; ++pFirst)
        std::allocator_traits<std::allocator<Record_14068EFA0>>::destroy(tAllocator, pFirst);
}
template __forceinline void std::vector<Record_14068EFA0>::_Destroy(Record_14068EFA0*, Record_14068EFA0*);
template<> [[noreturn]] void std::vector<Record_14068EFA0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014068EFA0
template Record_14068EFA0* std::vector<Record_14068EFA0>::_Emplace_reallocate<Record_14068EFA0>(Record_14068EFA0* const pWhere, Record_14068EFA0&& tValue);
