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
struct Array_14057EA60;
void sub_000000014057EA60(Array_14057EA60*, Array_14057EA60*);   // 0x000000014057EA60
struct PointerArray_1405A3410;
void sub_00000001405A3410(PointerArray_1405A3410*);   // 0x00000001405A3410
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// An array with room for N elements in place; the top bit of the capacity says that it uses that room.
template <class T, unsigned long long N> struct InPlaceArray
{
    T* pData;                            // 0x00
    unsigned long long nSize;            // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bInPlace : 1;
    alignas(8) char aBuffer[sizeof(T) * N];   // 0x18

    InPlaceArray()
    {
        nSize = 0;
        pData = reinterpret_cast<T*>(aBuffer);
        nCapacity = N;
        bInPlace = 1;
    }
    void Set(T* pNew, unsigned long long nNew)
    {
        pData = pNew;
        nCapacity = nNew;
        bInPlace = 0;
    }
    T* Grow(unsigned long long nNew)
    {
        T* const pNew = static_cast<T*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(T), 16));
        pData = pNew;
        nCapacity = nNew;
        bInPlace = 0;
        return pNew;
    }
    const T* begin() const { return pData; }
    const T* end() const { return pData + nSize; }
    void Assign(const T* pFirst, const T* const pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            T* pTo = nCount > N ? Grow(nCount) : pData;
            Copy(pFirst, pLast, pTo);
            nSize = nCount;
        }
    }
    template <class I> void AssignT(I pFirst, I pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            T* pTo = nCount > N ? Grow(nCount) : pData;
            Copy(pFirst, pLast, pTo);
            nSize = nCount;
        }
    }
    struct Span
    {
        const T* p;
        unsigned long long n;
        Span(const T* a, unsigned long long b) : p(a), n(b) {}
        const T* begin() const { return p; }
        const T* end() const { return p + n; }
    };
    struct Range
    {
        const T* f;
        const T* l;
        Range(const T* a, const T* b) : f(a), l(b) {}
    };
    Span View() const { return Span(pData, nSize); }
    void AssignS(Span s) { Assign(s.begin(), s.end()); }
    void AssignSR(const Span& s) { Assign(s.begin(), s.end()); }
    void AssignR(const Range& s) { Assign(s.f, s.l); }
    void AssignV(Range s) { Assign(s.f, s.l); }
    void Append(const T* p, unsigned long long n) { Assign(p, p + n); }
    void AssignN(const T* p, unsigned long long n) { const T* const pLast = p + n; Assign(p, pLast); }
    static void Copy(const T* pFirst, const T* pLast, T* pTo)
    {
        for (; pFirst != pLast; ++pFirst, ++pTo)
            ::new (static_cast<void*>(pTo)) T(*pFirst);
    }
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { sub_000000014057EA60((Array_14057EA60*)(this), (Array_14057EA60*)(&tOther)); }
    InPlaceArray(const InPlaceArray& tOther)
    {
        nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;
        const T* pFirst = tOther.pData;
        const T* pLast = pFirst + tOther.nSize;
        const unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            T* pTo = pData;
            if (nCount > N)
            {
                pTo = static_cast<T*>(sub_0000000140BB4BD0()->Allocate(nCount * sizeof(T), 16));
                pData = pTo;
                nCapacity = nCount;
                bInPlace = 0;
            }
            for (; pFirst != pLast; ++pFirst, ++pTo)
                ::new (static_cast<void*>(pTo)) T(*pFirst);
            nSize = nCount;
        }
    }
};
struct SmallArray_140839220
{
    InPlaceArray<CountedRef, 3> tItems;   // 0x00
    SmallArray_140839220(const SmallArray_140839220&) = default;
    SmallArray_140839220(SmallArray_140839220&&) = default;
    ~SmallArray_140839220() { sub_00000001405A3410((PointerArray_1405A3410*)(this)); }
};

struct SmallArray_140839220;
SmallArray_140839220* sub_0000000140839220(void*, const SmallArray_140839220*, const SmallArray_140839220*, SmallArray_140839220*);   // 0x0000000140839220
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<SmallArray_140839220>
{
public:
    typedef SmallArray_140839220 value_type;
    allocator() {}
    SmallArray_140839220* allocate(size_t n) { return static_cast<SmallArray_140839220*>(sub_00000001406DC3E0()->Allocate(n * sizeof(SmallArray_140839220), alignof(SmallArray_140839220))); }
    void deallocate(SmallArray_140839220* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline SmallArray_140839220* std::vector<SmallArray_140839220>::_Umove(SmallArray_140839220* pFirst, SmallArray_140839220* pLast, SmallArray_140839220* pTo) { return (SmallArray_140839220*)sub_0000000140839220(nullptr, (const SmallArray_140839220*)(pFirst), (const SmallArray_140839220*)(pLast), (SmallArray_140839220*)(pTo)); }
template<> __forceinline void std::vector<SmallArray_140839220>::_Umove_if_noexcept(SmallArray_140839220* pFirst, SmallArray_140839220* pLast, SmallArray_140839220* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<SmallArray_140839220>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<SmallArray_140839220>::_Change_array(SmallArray_140839220* const pNew, const size_t nSize, const size_t nCapacity)
{
    SmallArray_140839220*& pFirst = _Mypair._Myval2._Myfirst;
    SmallArray_140839220*& pLast = _Mypair._Myval2._Mylast;
    SmallArray_140839220*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<SmallArray_140839220>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x0000000140838650
template SmallArray_140839220* std::vector<SmallArray_140839220>::_Emplace_reallocate<SmallArray_140839220>(SmallArray_140839220* const pWhere, SmallArray_140839220&& tValue);
