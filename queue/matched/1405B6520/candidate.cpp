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
struct Member38_14057E040;
void sub_000000014057ED20(Member38_14057E040*, Member38_14057E040*);   // 0x000000014057ED20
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
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { sub_000000014057ED20((Member38_14057E040*)(this), (Member38_14057E040*)(&tOther)); }
};
struct Record_1405BB5F0
{
    InPlaceArray<0x40, 4> tItems;   // 0x00
    int nValue;                     // 0x58
    void* pValue;                   // 0x60

    Record_1405BB5F0(const Record_1405BB5F0& tOther);
    Record_1405BB5F0(Record_1405BB5F0&& tOther) : tItems(static_cast<InPlaceArray<0x40, 4>&&>(tOther.tItems)), nValue(tOther.nValue), pValue(tOther.pValue) {}
    ~Record_1405BB5F0();
};

struct Record_1405973C0;
void sub_00000001405973C0(Record_1405973C0*, Record_1405973C0*);   // 0x00000001405973C0
struct Object_1405587A0
{
    void* aData[sizeof(Record_1405BB5F0) / 8];

    Object_1405587A0(const Object_1405587A0& tOther);   // 0x00000001405587A0
};
struct Record;
Record* sub_00000001405BB5F0(void*, Record*, Record*, Record*);   // 0x00000001405BB5F0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405BB5F0>
{
public:
    typedef Record_1405BB5F0 value_type;
    allocator() {}
    Record_1405BB5F0* allocate(size_t n) { return static_cast<Record_1405BB5F0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405BB5F0), alignof(Record_1405BB5F0))); }
    void deallocate(Record_1405BB5F0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_1405BB5F0>>(Record_1405BB5F0* pFirst, Record_1405BB5F0* const pLast, std::allocator<Record_1405BB5F0>&) { sub_00000001405973C0((Record_1405973C0*)(pFirst), (Record_1405973C0*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405BB5F0>>::construct<Record_1405BB5F0, const Record_1405BB5F0&>(std::allocator<Record_1405BB5F0>& tAllocator, Record_1405BB5F0* const pWhere, const Record_1405BB5F0& tValue) { ::new (static_cast<void*>(pWhere)) Object_1405587A0(reinterpret_cast<const Object_1405587A0&>(tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405BB5F0>>::construct<Record_1405BB5F0, Record_1405BB5F0&>(std::allocator<Record_1405BB5F0>& tAllocator, Record_1405BB5F0* const pWhere, Record_1405BB5F0& tValue) { ::new (static_cast<void*>(pWhere)) Object_1405587A0(reinterpret_cast<const Object_1405587A0&>(tValue)); }
template<> __forceinline Record_1405BB5F0* std::vector<Record_1405BB5F0>::_Umove(Record_1405BB5F0* pFirst, Record_1405BB5F0* pLast, Record_1405BB5F0* pTo) { return (Record_1405BB5F0*)sub_00000001405BB5F0(nullptr, (Record*)(pFirst), (Record*)(pLast), (Record*)(pTo)); }
template<> __forceinline void std::vector<Record_1405BB5F0>::_Umove_if_noexcept(Record_1405BB5F0* pFirst, Record_1405BB5F0* pLast, Record_1405BB5F0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1405BB5F0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1405BB5F0>::_Change_array(Record_1405BB5F0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1405BB5F0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405BB5F0*& pLast = _Mypair._Myval2._Mylast;
    Record_1405BB5F0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1405BB5F0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405B6520
template Record_1405BB5F0* std::vector<Record_1405BB5F0>::_Emplace_reallocate<Record_1405BB5F0>(Record_1405BB5F0* const pWhere, Record_1405BB5F0&& tValue);
