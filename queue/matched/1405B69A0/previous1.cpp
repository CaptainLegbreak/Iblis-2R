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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
};
struct WeakRef
{
    void* pObject;         // 0x00
    RefCount* pRefCount;   // 0x08

    WeakRef(const WeakRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount)
            _InterlockedExchangeAdd(&pRefCount->nWeaks, 1);
    }
    WeakRef(WeakRef&& t) : pObject(t.pObject), pRefCount(t.pRefCount) { t.pRefCount = nullptr; }
    ~WeakRef()
    {
        if (pRefCount)
            pRefCount->ReleaseWeak();
    }
};
struct Vector3 { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Record_1405BB710
{
    void* pFirst;                // 0x00
    WeakRef tOwner;              // 0x08
    Vector3 tPosition;           // 0x18
    Quaternion tRotation;        // 0x24
};

struct Record_1405BB710;
Record_1405BB710* sub_00000001405BB710(void*, Record_1405BB710*, Record_1405BB710*, Record_1405BB710*);   // 0x00000001405BB710
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405BB710>
{
public:
    typedef Record_1405BB710 value_type;
    allocator() {}
    Record_1405BB710* allocate(size_t n) { return static_cast<Record_1405BB710*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405BB710), alignof(Record_1405BB710))); }
    void deallocate(Record_1405BB710* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1405BB710* std::vector<Record_1405BB710>::_Umove(Record_1405BB710* pFirst, Record_1405BB710* pLast, Record_1405BB710* pTo) { return (Record_1405BB710*)sub_00000001405BB710(nullptr, (Record_1405BB710*)(pFirst), (Record_1405BB710*)(pLast), (Record_1405BB710*)(pTo)); }
template<> __forceinline void std::vector<Record_1405BB710>::_Umove_if_noexcept(Record_1405BB710* pFirst, Record_1405BB710* pLast, Record_1405BB710* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1405BB710>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1405BB710>::_Change_array(Record_1405BB710* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1405BB710*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405BB710*& pLast = _Mypair._Myval2._Mylast;
    Record_1405BB710*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1405BB710>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405B69A0
template Record_1405BB710* std::vector<Record_1405BB710>::_Emplace_reallocate<Record_1405BB710>(Record_1405BB710* const pWhere, Record_1405BB710&& tValue);
