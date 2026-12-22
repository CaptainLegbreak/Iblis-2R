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
struct Record_1405D1380
{
    InPlaceArray<0x680, 8> tItems;       // 0x000
    void* pNext = nullptr;                         // 0x698
};

struct Element_1405974B0;
void sub_00000001405974B0(Element_1405974B0*, Element_1405974B0*);   // 0x00000001405974B0
struct Object_1405C6B50;
void sub_00000001405C6B50(void*, Object_1405C6B50*, const Object_1405C6B50*);   // 0x00000001405C6B50
struct Element_1405D1380;
Element_1405D1380* sub_00000001405D1380(void*, Element_1405D1380*, Element_1405D1380*, Element_1405D1380*);   // 0x00000001405D1380
struct Element_1405D12F0;
struct Vector_1405D12F0;
void sub_00000001405D12F0(Vector_1405D12F0*, Element_1405D12F0*, unsigned long long, unsigned long long);   // 0x00000001405D12F0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405D1380>
{
public:
    typedef Record_1405D1380 value_type;
    allocator() {}
    Record_1405D1380* allocate(size_t n) { return static_cast<Record_1405D1380*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405D1380), alignof(Record_1405D1380))); }
    void deallocate(Record_1405D1380* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_1405D1380>>(Record_1405D1380* pFirst, Record_1405D1380* const pLast, std::allocator<Record_1405D1380>&) { sub_00000001405974B0((Element_1405974B0*)(pFirst), (Element_1405974B0*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405D1380>>::construct<Record_1405D1380, const Record_1405D1380&>(std::allocator<Record_1405D1380>& tAllocator, Record_1405D1380* const pWhere, const Record_1405D1380& tValue) { sub_00000001405C6B50(nullptr, (Object_1405C6B50*)(pWhere), (const Object_1405C6B50*)(&tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405D1380>>::construct<Record_1405D1380, Record_1405D1380&>(std::allocator<Record_1405D1380>& tAllocator, Record_1405D1380* const pWhere, Record_1405D1380& tValue) { sub_00000001405C6B50(nullptr, (Object_1405C6B50*)(pWhere), (const Object_1405C6B50*)(&tValue)); }
template<> __forceinline Record_1405D1380* std::vector<Record_1405D1380>::_Umove(Record_1405D1380* pFirst, Record_1405D1380* pLast, Record_1405D1380* pTo) { return (Record_1405D1380*)sub_00000001405D1380(nullptr, (Element_1405D1380*)(pFirst), (Element_1405D1380*)(pLast), (Element_1405D1380*)(pTo)); }
template<> __forceinline void std::vector<Record_1405D1380>::_Umove_if_noexcept(Record_1405D1380* pFirst, Record_1405D1380* pLast, Record_1405D1380* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1405D1380>::_Change_array(Record_1405D1380* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405D12F0((Vector_1405D12F0*)(this), (Element_1405D12F0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_1405D1380>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x0000000140603F60
template<> template<> Record_1405D1380* std::vector<Record_1405D1380>::_Emplace_reallocate<>(Record_1405D1380* const pWhere)
{
    Record_1405D1380*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405D1380*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    size_t const& nNewSizeR = nNewSize;
    const size_t nNewCapacity = _Calculate_growth(nNewSizeR);
    Record_1405D1380* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Record_1405D1380>>::construct(_Getal(), pNew + nWhere);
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
