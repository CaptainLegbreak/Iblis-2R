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

struct Record_140854250;
Record_140854250* sub_0000000140854250(Record_140854250*, const Record_140854250*);   // 0x0000000140854250
struct Record_140846080
{
    void* aData[41];

    Record_140846080(const Record_140846080& tOther) { sub_0000000140854250((Record_140854250*)(this), (const Record_140854250*)(&tOther)); }
    Record_140846080(Record_140846080&& tOther);   // 0x0000000140846080
    Record_140846080& operator=(Record_140846080&& tOther);
    ~Record_140846080();   // 0x0000000140533370
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140846080>
{
public:
    typedef Record_140846080 value_type;
    allocator() {}
    Record_140846080* allocate(size_t n) { return static_cast<Record_140846080*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_140846080), alignof(Record_140846080))); }
    void deallocate(Record_140846080* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_140846080* std::vector<Record_140846080>::_Umove(Record_140846080* pFirst, Record_140846080* pLast, Record_140846080* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_140846080>::_Umove_if_noexcept(Record_140846080* pFirst, Record_140846080* pLast, Record_140846080* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_140846080>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_140846080>::_Change_array(Record_140846080* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_140846080*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140846080*& pLast = _Mypair._Myval2._Mylast;
    Record_140846080*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_140846080>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001408531A0
template<> template<> Record_140846080* std::vector<Record_140846080>::_Emplace_reallocate<Record_140846080>(Record_140846080* const pWhere, Record_140846080&& tValue)
{
    Record_140846080*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140846080*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Record_140846080* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_140846080>>::construct(_Getal(), pNew + nWhere, std::forward<Record_140846080>(tValue));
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
