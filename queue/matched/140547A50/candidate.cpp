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

// An array with room for N elements in place.
struct Member38_14050F630;
void sub_0000000140510310(Member38_14050F630*, Member38_14050F630*);   // 0x0000000140510310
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
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { sub_0000000140510310((Member38_14050F630*)(this), (Member38_14050F630*)(&tOther)); }
};
struct Record_14054CB20
{
    InPlaceArray<0x40, 4> tItems;   // 0x00
    int nValue;                     // 0x58
    void* pValue;                   // 0x60

    Record_14054CB20(const Record_14054CB20& tOther);
    Record_14054CB20(Record_14054CB20&& tOther) : tItems(static_cast<InPlaceArray<0x40, 4>&&>(tOther.tItems)), nValue(tOther.nValue), pValue(tOther.pValue) {}
    ~Record_14054CB20();
};

struct Record_140528A90;
void sub_0000000140528A90(Record_140528A90*, Record_140528A90*);   // 0x0000000140528A90
struct Object_1404E9F00
{
    void* aData[sizeof(Record_14054CB20) / 8];

    Object_1404E9F00(const Object_1404E9F00& tOther);   // 0x00000001404E9F00
};
struct Record;
Record* sub_000000014054CB20(void*, Record*, Record*, Record*);   // 0x000000014054CB20
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14054CB20>
{
public:
    typedef Record_14054CB20 value_type;
    allocator() {}
    Record_14054CB20* allocate(size_t n) { return static_cast<Record_14054CB20*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_14054CB20), alignof(Record_14054CB20))); }
    void deallocate(Record_14054CB20* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_14054CB20>>(Record_14054CB20* pFirst, Record_14054CB20* const pLast, std::allocator<Record_14054CB20>&) { sub_0000000140528A90((Record_140528A90*)(pFirst), (Record_140528A90*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_14054CB20>>::construct<Record_14054CB20, const Record_14054CB20&>(std::allocator<Record_14054CB20>& tAllocator, Record_14054CB20* const pWhere, const Record_14054CB20& tValue) { ::new (static_cast<void*>(pWhere)) Object_1404E9F00(reinterpret_cast<const Object_1404E9F00&>(tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_14054CB20>>::construct<Record_14054CB20, Record_14054CB20&>(std::allocator<Record_14054CB20>& tAllocator, Record_14054CB20* const pWhere, Record_14054CB20& tValue) { ::new (static_cast<void*>(pWhere)) Object_1404E9F00(reinterpret_cast<const Object_1404E9F00&>(tValue)); }
template<> __forceinline Record_14054CB20* std::vector<Record_14054CB20>::_Umove(Record_14054CB20* pFirst, Record_14054CB20* pLast, Record_14054CB20* pTo) { return (Record_14054CB20*)sub_000000014054CB20(nullptr, (Record*)(pFirst), (Record*)(pLast), (Record*)(pTo)); }
template<> __forceinline void std::vector<Record_14054CB20>::_Umove_if_noexcept(Record_14054CB20* pFirst, Record_14054CB20* pLast, Record_14054CB20* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_14054CB20>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_14054CB20>::_Change_array(Record_14054CB20* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14054CB20*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14054CB20*& pLast = _Mypair._Myval2._Mylast;
    Record_14054CB20*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_14054CB20>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140547A50
template Record_14054CB20* std::vector<Record_14054CB20>::_Emplace_reallocate<Record_14054CB20>(Record_14054CB20* const pWhere, Record_14054CB20&& tValue);
