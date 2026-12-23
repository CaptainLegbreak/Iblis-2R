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

struct Entry_1406FC7C0;
struct Object_1401B03A0;
struct Object_00000001401B0410;
Entry_1406FC7C0* sub_00000001406FC7C0(Entry_1406FC7C0* pThis, const Entry_1406FC7C0* pOther);   // 0x00000001406FC7C0
Object_1401B03A0* sub_00000001401B03A0(Object_1401B03A0* pThis, Object_1401B03A0* pOther);   // 0x00000001401B03A0
void sub_00000001401B0410(Object_00000001401B0410* pThis);   // 0x00000001401B0410

// A record with a shared reference and a string: it moves, copies and goes away through functions of its own.
struct Record_1406FEBD0
{
    void* aData[16];

    Record_1406FEBD0(const Record_1406FEBD0& tOther) { sub_00000001406FC7C0(reinterpret_cast<Entry_1406FC7C0*>(this), reinterpret_cast<const Entry_1406FC7C0*>(&tOther)); }
    Record_1406FEBD0(Record_1406FEBD0&& tOther) { sub_00000001401B03A0(reinterpret_cast<Object_1401B03A0*>(this), reinterpret_cast<Object_1401B03A0*>(&tOther)); }
    ~Record_1406FEBD0() { sub_00000001401B0410(reinterpret_cast<Object_00000001401B0410*>(this)); }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1406FEBD0>
{
public:
    typedef Record_1406FEBD0 value_type;
    allocator() {}
    Record_1406FEBD0* allocate(size_t n) { return static_cast<Record_1406FEBD0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1406FEBD0), alignof(Record_1406FEBD0))); }
    void deallocate(Record_1406FEBD0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1406FEBD0* std::vector<Record_1406FEBD0>::_Umove(Record_1406FEBD0* pFirst, Record_1406FEBD0* pLast, Record_1406FEBD0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1406FEBD0>::_Umove_if_noexcept(Record_1406FEBD0* pFirst, Record_1406FEBD0* pLast, Record_1406FEBD0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1406FEBD0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1406FEBD0>::_Change_array(Record_1406FEBD0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1406FEBD0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1406FEBD0*& pLast = _Mypair._Myval2._Mylast;
    Record_1406FEBD0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> __forceinline void std::_Destroy_range<std::allocator<Record_1406FEBD0>>(Record_1406FEBD0* pFirst, Record_1406FEBD0* const pLast, std::allocator<Record_1406FEBD0>& tAllocator)
{
    for (; pFirst != pLast; ++pFirst)
        std::allocator_traits<std::allocator<Record_1406FEBD0>>::destroy(tAllocator, pFirst);
}
template __forceinline void std::vector<Record_1406FEBD0>::_Destroy(Record_1406FEBD0*, Record_1406FEBD0*);
template<> [[noreturn]] void std::vector<Record_1406FEBD0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001406FEBD0
template Record_1406FEBD0* std::vector<Record_1406FEBD0>::_Emplace_reallocate<Record_1406FEBD0>(Record_1406FEBD0* const pWhere, Record_1406FEBD0&& tValue);
