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
struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0*, const View_1400F2880*);   // 0x00000001400F2880
struct String_14025D300
{
    void* aData[0xB8 / 8];

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    String_14025D300(const String_14025D300& tOther) { sub_00000001400F2880((String_1400357E0*)(this), (const View_1400F2880*)(&tOther)); }
};
struct Vector3 { float x, y, z; };
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct StringView_1401F2B60;
struct String_1401F2B60;
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60
template <class T> struct OneMember { T v; };
// A string that owns its storage unless the capacity is negative.
struct Inner_1404B0A80
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    Inner_1404B0A80(const Inner_1404B0A80& tOther) { sub_00000001401F2B60(reinterpret_cast<String_1401F2B60*>(this), reinterpret_cast<const StringView_1401F2B60*>(&tOther)); }
};
struct Object_140533370 { void* a[0x160 / 8]; ~Object_140533370(); };   // 0x0000000140533370
struct Block { float a[4]; };
struct Record_140899910
{
    Vector3 tFirst;            // 0x000
    Vector3 tSecond;           // 0x00C
    String_14025D300 tPath;    // 0x018
    int nFirst;                // 0x0D0
    SharedRef tObject;         // 0x0D8
    Inner_1404B0A80 tName;     // 0x0E8
    Block tBlock;              // 0x140
    int nSecond;               // 0x150
    int nThird;                // 0x154
    bool bValue;               // 0x158
    Record_140899910(const Record_140899910&) = default;
    Record_140899910(Record_140899910&&);
    ~Record_140899910() { reinterpret_cast<Object_140533370*>(this)->~Object_140533370(); }
};

struct Element_14052FF60
{
    unsigned char aData[0x160];

    Element_14052FF60(const Element_14052FF60& tOther);   // 0x00000001405332A0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140899910>
{
public:
    typedef Record_140899910 value_type;
    allocator() {}
    Record_140899910* allocate(size_t n) { return static_cast<Record_140899910*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_140899910), alignof(Record_140899910))); }
    void deallocate(Record_140899910* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_140899910>>::construct<Record_140899910, Record_140899910>(std::allocator<Record_140899910>& tAllocator, Record_140899910* const pWhere, Record_140899910&& tValue) { ::new (static_cast<void*>(pWhere)) Element_14052FF60(reinterpret_cast<const Element_14052FF60&>(tValue)); }
template<> __forceinline Record_140899910* std::vector<Record_140899910>::_Umove(Record_140899910* pFirst, Record_140899910* pLast, Record_140899910* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_140899910>::_Umove_if_noexcept(Record_140899910* pFirst, Record_140899910* pLast, Record_140899910* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_140899910>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_140899910>::_Change_array(Record_140899910* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_140899910*& pFirst = _Mypair._Myval2._Myfirst;
    Record_140899910*& pLast = _Mypair._Myval2._Mylast;
    Record_140899910*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_140899910>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140899910
template Record_140899910* std::vector<Record_140899910>::_Emplace_reallocate<Record_140899910>(Record_140899910* const pWhere, Record_140899910&& tValue);
