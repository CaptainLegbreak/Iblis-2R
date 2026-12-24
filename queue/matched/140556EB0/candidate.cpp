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

#include <memory>
#include <functional>
struct Record_140561960
{
    void* pFirst;                                   // 0x00
    std::unique_ptr<void, void (*)(void*)> tOwned;  // 0x08, the deleter, then the pointer
    void* aData[3];                                 // 0x18
    Record_140561960(Record_140561960&& t) : pFirst(t.pFirst), tOwned(std::move(t.tOwned)) { aData[0] = t.aData[0]; aData[1] = t.aData[1]; aData[2] = t.aData[2]; }
};

struct Record_140561960;
Record_140561960* sub_0000000140561960(Record_140561960*, Record_140561960*, Record_140561960*);   // 0x0000000140561960
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140561960>
{
public:
    typedef Record_140561960 value_type;
    allocator() {}
    Record_140561960* allocate(size_t n) { return static_cast<Record_140561960*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_140561960), alignof(Record_140561960))); }
    void deallocate(Record_140561960* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_140561960* std::vector<Record_140561960>::_Umove(Record_140561960* pFirst, Record_140561960* pLast, Record_140561960* pTo) { return (Record_140561960*)sub_0000000140561960((Record_140561960*)(pFirst), (Record_140561960*)(pLast), (Record_140561960*)(pTo)); }
template<> __forceinline void std::vector<Record_140561960>::_Umove_if_noexcept(Record_140561960* pFirst, Record_140561960* pLast, Record_140561960* pTo) { _Umove(pFirst, pLast, pTo); }
template<> __forceinline void std::vector<Record_140561960>::_Change_array(Record_140561960* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_140561960*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140561960*& pLast = _Mypair._Myval2._Mylast;
    Record_140561960*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_140561960>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140556EB0
template Record_140561960* std::vector<Record_140561960>::_Emplace_reallocate<Record_140561960>(Record_140561960* const pWhere, Record_140561960&& tValue);
