// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#include <new>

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

struct Record_140854340
{
    void* aData[74];

    Record_140854340(const Record_140854340& tOther);   // 0x0000000140854340
};
struct Record_140845E20
{
    void* aData[74];

    Record_140845E20(const Record_140845E20& tOther) { new ((void*)this) Record_140854340(reinterpret_cast<const Record_140854340&>(tOther)); }
    Record_140845E20(Record_140845E20&& tOther);   // 0x0000000140845E20
    Record_140845E20& operator=(Record_140845E20&& tOther);
};

struct Entry_140846840;
struct Vector_140846840;
void sub_0000000140846840(Vector_140846840*, Entry_140846840*, unsigned long long, unsigned long long);   // 0x0000000140846840
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140845E20>
{
public:
    typedef Record_140845E20 value_type;
    allocator() {}
    Record_140845E20* allocate(size_t n) { return static_cast<Record_140845E20*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_140845E20), alignof(Record_140845E20))); }
    void deallocate(Record_140845E20* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_140845E20* std::vector<Record_140845E20>::_Umove(Record_140845E20* pFirst, Record_140845E20* pLast, Record_140845E20* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_140845E20>::_Umove_if_noexcept(Record_140845E20* pFirst, Record_140845E20* pLast, Record_140845E20* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_140845E20>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_140845E20>::_Change_array(Record_140845E20* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140846840((Vector_140846840*)(this), (Entry_140846840*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_140845E20>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140852FD0
template<> template<> Record_140845E20* std::vector<Record_140845E20>::_Emplace_reallocate<Record_140845E20>(Record_140845E20* const pWhere, Record_140845E20&& tValue)
{
    Record_140845E20*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140845E20*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_140845E20* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_140845E20>>::construct(_Getal(), pNew + nWhere, std::forward<Record_140845E20>(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}
