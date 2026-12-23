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
struct Array_14057EC00;
void sub_000000014057EC00(Array_14057EC00*, Array_14057EC00*);   // 0x000000014057EC00
struct HandleArray_14057EB70;
void sub_000000014057EB70(HandleArray_14057EB70*);   // 0x000000014057EB70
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
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { sub_000000014057EC00((Array_14057EC00*)(this), (Array_14057EC00*)(&tOther)); }
    InPlaceArray(const InPlaceArray& tOther)
    {
        const InPlaceArray* const& pOther = &tOther;
        nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;
        const T* pLast = pOther->pData + pOther->nSize;
        const T* pFirst = pOther->pData;
        unsigned long long nCount = pLast - pFirst;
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
            Copy(pFirst, pLast, pTo);
            nSize = nCount;
        }
    }
    ~InPlaceArray() { sub_000000014057EB70((HandleArray_14057EB70*)(this)); }
};
extern const void* const g_0000000141658BC0;   // 0x0000000141658BC0
struct Handle
{
    const void* nId;

    Handle(const Handle& t) : nId(t.nId) {}
    Handle(Handle&& t) : nId(t.nId) { t.nId = (*(const void**)&g_0000000141658BC0); }
    ~Handle() { nId = (*(const void**)&g_0000000141658BC0); }
};
struct Item { void* pValue; CountedRef tOwner; };
struct Record_1405BB4A0
{
    Handle tHandle;                  // 0x00
    InPlaceArray<Item, 1> tItems;    // 0x08
    Record_1405BB4A0(const Record_1405BB4A0&) = default;
    Record_1405BB4A0(Record_1405BB4A0&&) = default;
    ~Record_1405BB4A0() {}
};

struct Record_1405BB4A0;
Record_1405BB4A0* sub_00000001405BB4A0(void*, Record_1405BB4A0*, Record_1405BB4A0*, Record_1405BB4A0*);   // 0x00000001405BB4A0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405BB4A0>
{
public:
    typedef Record_1405BB4A0 value_type;
    allocator() {}
    Record_1405BB4A0* allocate(size_t n) { return static_cast<Record_1405BB4A0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405BB4A0), alignof(Record_1405BB4A0))); }
    void deallocate(Record_1405BB4A0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1405BB4A0* std::vector<Record_1405BB4A0>::_Umove(Record_1405BB4A0* pFirst, Record_1405BB4A0* pLast, Record_1405BB4A0* pTo) { return (Record_1405BB4A0*)sub_00000001405BB4A0(nullptr, (Record_1405BB4A0*)(pFirst), (Record_1405BB4A0*)(pLast), (Record_1405BB4A0*)(pTo)); }
template<> __forceinline void std::vector<Record_1405BB4A0>::_Umove_if_noexcept(Record_1405BB4A0* pFirst, Record_1405BB4A0* pLast, Record_1405BB4A0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1405BB4A0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1405BB4A0>::_Change_array(Record_1405BB4A0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1405BB4A0*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1405BB4A0*& pLast = _Mypair._Myval2._Mylast;
    Record_1405BB4A0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1405BB4A0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405B6090
template Record_1405BB4A0* std::vector<Record_1405BB4A0>::_Emplace_reallocate<Record_1405BB4A0>(Record_1405BB4A0* const pWhere, Record_1405BB4A0&& tValue);
