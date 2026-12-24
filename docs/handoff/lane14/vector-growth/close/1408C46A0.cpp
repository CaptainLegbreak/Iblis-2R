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

struct Record_1408C5750;
Record_1408C5750* sub_00000001408C5750(Record_1408C5750*, const Record_1408C5750*);   // 0x00000001408C5750
struct Record_1408B7500
{
    void* aData[41];

    Record_1408B7500(const Record_1408B7500& tOther) { sub_00000001408C5750((Record_1408C5750*)(this), (const Record_1408C5750*)(&tOther)); }
    Record_1408B7500(Record_1408B7500&& tOther);   // 0x00000001408B7500
    Record_1408B7500& operator=(Record_1408B7500&& tOther);
    ~Record_1408B7500();   // 0x00000001405A1CA0
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1408B7500>
{
public:
    typedef Record_1408B7500 value_type;
    allocator() {}
    Record_1408B7500* allocate(size_t n) { return static_cast<Record_1408B7500*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1408B7500), alignof(Record_1408B7500))); }
    void deallocate(Record_1408B7500* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1408B7500* std::vector<Record_1408B7500>::_Umove(Record_1408B7500* pFirst, Record_1408B7500* pLast, Record_1408B7500* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1408B7500>::_Umove_if_noexcept(Record_1408B7500* pFirst, Record_1408B7500* pLast, Record_1408B7500* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1408B7500>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1408B7500>::_Change_array(Record_1408B7500* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1408B7500*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1408B7500*& pLast = _Mypair._Myval2._Mylast;
    Record_1408B7500*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1408B7500>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408C46A0
template<> template<> Record_1408B7500* std::vector<Record_1408B7500>::_Emplace_reallocate<Record_1408B7500>(Record_1408B7500* const pWhere, Record_1408B7500&& tValue)
{
    Record_1408B7500*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1408B7500*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_1408B7500* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_1408B7500>>::construct(_Getal(), pNew + nWhere, std::forward<Record_1408B7500>(tValue));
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
