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

// An array with room for N elements in place.
template <int nBytes, unsigned long long N> struct InPlaceArray
{
    void* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bInPlace : 1;     // 0x10, bit 63
    alignas(8) char aBuffer[nBytes]; // 0x18

    InPlaceArray()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = N;
        bInPlace = 1;
    }
};
struct Record_1405627D0
{
    InPlaceArray<0x680, 8> tItems;       // 0x000
    void* pNext = nullptr;                         // 0x698
};

struct Element_140528B80;
void sub_0000000140528B80(Element_140528B80*, Element_140528B80*);   // 0x0000000140528B80
struct Object_140557FA0;
void sub_0000000140557FA0(void*, Object_140557FA0*, const Object_140557FA0*);   // 0x0000000140557FA0
struct Element_1405627D0;
Element_1405627D0* sub_00000001405627D0(void*, Element_1405627D0*, Element_1405627D0*, Element_1405627D0*);   // 0x00000001405627D0
struct Element_140562740;
struct Vector_140562740;
void sub_0000000140562740(Vector_140562740*, Element_140562740*, unsigned long long, unsigned long long);   // 0x0000000140562740
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405627D0>
{
public:
    typedef Record_1405627D0 value_type;
    allocator() {}
    Record_1405627D0* allocate(size_t n) { return static_cast<Record_1405627D0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1405627D0), alignof(Record_1405627D0))); }
    void deallocate(Record_1405627D0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_1405627D0>>(Record_1405627D0* pFirst, Record_1405627D0* const pLast, std::allocator<Record_1405627D0>&) { sub_0000000140528B80((Element_140528B80*)(pFirst), (Element_140528B80*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405627D0>>::construct<Record_1405627D0, const Record_1405627D0&>(std::allocator<Record_1405627D0>& tAllocator, Record_1405627D0* const pWhere, const Record_1405627D0& tValue) { sub_0000000140557FA0(nullptr, (Object_140557FA0*)(pWhere), (const Object_140557FA0*)(&tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405627D0>>::construct<Record_1405627D0, Record_1405627D0&>(std::allocator<Record_1405627D0>& tAllocator, Record_1405627D0* const pWhere, Record_1405627D0& tValue) { sub_0000000140557FA0(nullptr, (Object_140557FA0*)(pWhere), (const Object_140557FA0*)(&tValue)); }
template<> __forceinline Record_1405627D0* std::vector<Record_1405627D0>::_Umove(Record_1405627D0* pFirst, Record_1405627D0* pLast, Record_1405627D0* pTo) { return (Record_1405627D0*)sub_00000001405627D0(nullptr, (Element_1405627D0*)(pFirst), (Element_1405627D0*)(pLast), (Element_1405627D0*)(pTo)); }
template<> __forceinline void std::vector<Record_1405627D0>::_Umove_if_noexcept(Record_1405627D0* pFirst, Record_1405627D0* pLast, Record_1405627D0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1405627D0>::_Change_array(Record_1405627D0* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140562740((Vector_140562740*)(this), (Element_140562740*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_1405627D0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140595090
template<> template<> Record_1405627D0* std::vector<Record_1405627D0>::_Emplace_reallocate<>(Record_1405627D0* const pWhere)
{
    Record_1405627D0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405627D0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    size_t const& nNewSizeR = nNewSize;
    const size_t nNewCapacity = _Calculate_growth(nNewSizeR);
    Record_1405627D0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_1405627D0>>::construct(_Getal(), pNew + nWhere);
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSizeR, nNewCapacity);
    return pNew + nWhere;
}
