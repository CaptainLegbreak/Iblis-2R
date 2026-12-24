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

struct Record_140557090;
Record_140557090* sub_0000000140557090(Record_140557090*, const Record_140557090*);   // 0x0000000140557090
struct Object_14050EF40;
Object_14050EF40* sub_000000014050EF40(Object_14050EF40*, Object_14050EF40*);   // 0x000000014050EF40
struct Record_140561740
{
    void* aData[27];

    Record_140561740(const Record_140561740& tOther) { sub_0000000140557090((Record_140557090*)(this), (const Record_140557090*)(&tOther)); }
    Record_140561740(Record_140561740&& tOther) { sub_000000014050EF40((Object_14050EF40*)(this), (Object_14050EF40*)(&tOther)); }
    Record_140561740& operator=(Record_140561740&& tOther);
    ~Record_140561740();
};

struct Entry1405289C0;
void sub_00000001405289C0(Entry1405289C0*, Entry1405289C0*);   // 0x00000001405289C0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140561740>
{
public:
    typedef Record_140561740 value_type;
    allocator() {}
    Record_140561740* allocate(size_t n) { return static_cast<Record_140561740*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_140561740), alignof(Record_140561740))); }
    void deallocate(Record_140561740* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_140561740>>(Record_140561740* pFirst, Record_140561740* const pLast, std::allocator<Record_140561740>&) { sub_00000001405289C0((Entry1405289C0*)(pFirst), (Entry1405289C0*)(pLast)); }
template<> __forceinline Record_140561740* std::vector<Record_140561740>::_Umove(Record_140561740* pFirst, Record_140561740* pLast, Record_140561740* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_140561740>::_Umove_if_noexcept(Record_140561740* pFirst, Record_140561740* pLast, Record_140561740* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_140561740>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_140561740>::_Change_array(Record_140561740* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_140561740*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140561740*& pLast = _Mypair._Myval2._Mylast;
    Record_140561740*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_140561740>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140561740
template Record_140561740* std::vector<Record_140561740>::_Emplace_reallocate<Record_140561740>(Record_140561740* const pWhere, Record_140561740&& tValue);
