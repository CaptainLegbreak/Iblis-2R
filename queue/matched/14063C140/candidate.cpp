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

    SharedRef() {}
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
};
// A counted object: its count is at 0xC4.
struct Buffer_14063C140 { char _pad00[0xC4]; long nRefs; };
struct BufferRef_14063C140
{
    Buffer_14063C140* p;
    BufferRef_14063C140(const BufferRef_14063C140& t) : p(t.p) { if (p) _InterlockedExchangeAdd(&p->nRefs, 1); }
    BufferRef_14063C140() {}
};
struct Resource_14063C140 { char _pad00[0x28]; short nRefs; };
struct ResourceRef_14063C140
{
    Resource_14063C140* p;
    ResourceRef_14063C140(const ResourceRef_14063C140& t) : p(t.p) { if (p) _InterlockedExchangeAdd16(&p->nRefs, 1); }
    ResourceRef_14063C140() {}
};
struct __declspec(align(16)) BlockA_000000014057CDD0
{
    float a[28];                        // 0x70 bytes
};

struct __declspec(align(16)) BlockB_000000014057CDD0
{
    float a[12];                        // 0x30 bytes
};

struct Buffer_000000014057CDD0
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
};

struct Object_000000014057CDD0
{
    bool bFlag;                         // 0x00
    BlockA_000000014057CDD0 tA;         // 0x10
    BlockB_000000014057CDD0 tB;         // 0x80
    Buffer_000000014057CDD0 tBuffer;    // 0xB0
};

// 0x000000014057CDD0
static __declspec(noinline) Object_000000014057CDD0* sub_000000014057CDD0(Object_000000014057CDD0* pThis, Object_000000014057CDD0* pOther)
{
    pThis->bFlag = pOther->bFlag;
    pThis->tA = pOther->tA;
    pThis->tB = pOther->tB;
    pThis->tBuffer.p00 = pOther->tBuffer.p00;
    pOther->tBuffer.p00 = 0;
    pThis->tBuffer.p08 = pOther->tBuffer.p08;
    pThis->tBuffer.p10 = pOther->tBuffer.p10;
    pOther->tBuffer.p08 = 0;
    pOther->tBuffer.p10 = 0;
    pThis->tBuffer.p18 = pOther->tBuffer.p18;
    pOther->tBuffer.p18 = 0;
    return pThis;
}
struct Owner;
void sub_000000014057CEA0(Owner*);   // 0x000000014057CEA0
struct alignas(16) Block { float a[40]; };
struct Record_14063C140
{
    bool bFlag;                        // 0x00
    Block tBlock;                      // 0x10
    BufferRef_14063C140 tBuffer;       // 0xB0
    SharedRef tObject;                 // 0xB8
    ResourceRef_14063C140 tResource;   // 0xC8

    Record_14063C140(const Record_14063C140&) = default;
    Record_14063C140(Record_14063C140&& tOther) { sub_000000014057CDD0(reinterpret_cast<Object_000000014057CDD0*>(this), reinterpret_cast<Object_000000014057CDD0*>(&tOther)); }
    ~Record_14063C140() { sub_000000014057CEA0(reinterpret_cast<Owner*>(this)); }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14063C140>
{
public:
    typedef Record_14063C140 value_type;
    allocator() {}
    Record_14063C140* allocate(size_t n) { return static_cast<Record_14063C140*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_14063C140), alignof(Record_14063C140))); }
    void deallocate(Record_14063C140* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_14063C140* std::vector<Record_14063C140>::_Umove(Record_14063C140* pFirst, Record_14063C140* pLast, Record_14063C140* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_14063C140>::_Umove_if_noexcept(Record_14063C140* pFirst, Record_14063C140* pLast, Record_14063C140* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_14063C140>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_14063C140>::_Change_array(Record_14063C140* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_14063C140*& pFirst = _Mypair._Myval2._Myfirst;
    Record_14063C140*& pLast = _Mypair._Myval2._Mylast;
    Record_14063C140*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> __forceinline void std::_Destroy_range<std::allocator<Record_14063C140>>(Record_14063C140* pFirst, Record_14063C140* const pLast, std::allocator<Record_14063C140>& tAllocator)
{
    for (; pFirst != pLast; ++pFirst)
        std::allocator_traits<std::allocator<Record_14063C140>>::destroy(tAllocator, pFirst);
}
template __forceinline void std::vector<Record_14063C140>::_Destroy(Record_14063C140*, Record_14063C140*);
template<> [[noreturn]] void std::vector<Record_14063C140>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014063C140
template Record_14063C140* std::vector<Record_14063C140>::_Emplace_reallocate<Record_14063C140>(Record_14063C140* const pWhere, Record_14063C140&& tValue);
