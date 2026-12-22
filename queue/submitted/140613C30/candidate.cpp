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
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedExchangeAdd16, _InterlockedCompareExchange)
// The counts of a shared object.
struct RefCount
{
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
// A shared reference; a copy of one whose object is gone is empty.
struct SharedRef
{
    void* pObject;         // 0x00
    RefCount* pRefCount;   // 0x08

    SharedRef(const SharedRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedRef(SharedRef&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    ~SharedRef();
};
struct Counted
{
    char _pad00[0xC4];
    long nRefs;    // 0xC4
};
// A counted pointer.
struct CountedRef
{
    Counted* p;

    CountedRef(const CountedRef& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    CountedRef(CountedRef&& t) : p(t.p) { t.p = nullptr; }
    ~CountedRef();
};
struct Shared16
{
    char _pad00[0x28];
    short nRefs;    // 0x28
};
struct SharedRef16
{
    Shared16* p;

    SharedRef16(const SharedRef16& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd16(&p->nRefs, 1);
    }
    SharedRef16(SharedRef16&& t) : p(t.p) { t.p = nullptr; }
    ~SharedRef16();
};
struct Entry_140613E40
{
    CountedRef tOwner;   // 0x00
    int nFirst;          // 0x08
    int nSecond;         // 0x0C
    int nThird;          // 0x10
    
};

struct Entry_140613E40;
struct Vector_140613E40;
void sub_0000000140613E40(Vector_140613E40*, Entry_140613E40*, unsigned long long, unsigned long long);   // 0x0000000140613E40
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Entry_140613E40>
{
public:
    typedef Entry_140613E40 value_type;
    allocator() {}
    Entry_140613E40* allocate(size_t n) { return static_cast<Entry_140613E40*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Entry_140613E40), alignof(Entry_140613E40))); }
    void deallocate(Entry_140613E40* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Entry_140613E40* std::vector<Entry_140613E40>::_Umove(Entry_140613E40* pFirst, Entry_140613E40* pLast, Entry_140613E40* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Entry_140613E40>::_Umove_if_noexcept(Entry_140613E40* pFirst, Entry_140613E40* pLast, Entry_140613E40* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Entry_140613E40>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Entry_140613E40>::_Change_array(Entry_140613E40* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140613E40((Vector_140613E40*)(this), (Entry_140613E40*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Entry_140613E40>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x0000000140613C30
template Entry_140613E40* std::vector<Entry_140613E40>::_Emplace_reallocate<Entry_140613E40>(Entry_140613E40* const pWhere, Entry_140613E40&& tValue);
