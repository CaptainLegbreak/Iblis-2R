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

#include <memory>
#include <functional>
struct Record_1405D0510
{
    void* pFirst;                                   // 0x00
    std::unique_ptr<void, void (*)(void*)> tOwned;  // 0x08, the deleter, then the pointer
    void* aData[3];                                 // 0x18
    Record_1405D0510(Record_1405D0510&& t) : pFirst(t.pFirst), tOwned(std::move(t.tOwned)) { aData[0] = t.aData[0]; aData[1] = t.aData[1]; aData[2] = t.aData[2]; }
};

struct Record_1405D0510;
Record_1405D0510* sub_00000001405D0510(Record_1405D0510*, Record_1405D0510*, Record_1405D0510*);   // 0x00000001405D0510
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405D0510>
{
public:
    typedef Record_1405D0510 value_type;
    allocator() {}
    Record_1405D0510* allocate(size_t n) { return static_cast<Record_1405D0510*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405D0510), alignof(Record_1405D0510))); }
    void deallocate(Record_1405D0510* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1405D0510* std::vector<Record_1405D0510>::_Umove(Record_1405D0510* pFirst, Record_1405D0510* pLast, Record_1405D0510* pTo) { return (Record_1405D0510*)sub_00000001405D0510((Record_1405D0510*)(pFirst), (Record_1405D0510*)(pLast), (Record_1405D0510*)(pTo)); }
template<> __forceinline void std::vector<Record_1405D0510>::_Umove_if_noexcept(Record_1405D0510* pFirst, Record_1405D0510* pLast, Record_1405D0510* pTo) { _Umove(pFirst, pLast, pTo); }
template<> __forceinline void std::vector<Record_1405D0510>::_Change_array(Record_1405D0510* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1405D0510*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405D0510*& pLast = _Mypair._Myval2._Mylast;
    Record_1405D0510*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1405D0510>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405C5A60
template Record_1405D0510* std::vector<Record_1405D0510>::_Emplace_reallocate<Record_1405D0510>(Record_1405D0510* const pWhere, Record_1405D0510&& tValue);
