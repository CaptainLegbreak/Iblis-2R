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

struct Item_140605840 { void* aData[6]; };
struct Array_1405A2CE0;
void sub_00000001405A2CE0(Array_1405A2CE0*, Array_1405A2CE0*);   // 0x00000001405A2CE0
struct Array_1405A2C50;
void sub_00000001405A2C50(Array_1405A2C50*);   // 0x00000001405A2C50
struct Item_140605840;
void sub_0000000140605840(const Item_140605840*, const Item_140605840*, Item_140605840*);   // 0x0000000140605840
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
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { sub_00000001405A2CE0((Array_1405A2CE0*)(this), (Array_1405A2CE0*)(&tOther)); }
    InPlaceArray(const InPlaceArray& tOther)
    {
        nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;
        const T* const pLast = tOther.pData + tOther.nSize;
        const T* pFirst = tOther.pData;
        const unsigned long long nCount = pLast - pFirst;
        unsigned long long const& nCountR = nCount;
        if (nCountR)
        {
            T* pTo = nCountR > N ? Grow(nCountR) : pData;
            sub_0000000140605840((const Item_140605840*)(pFirst), (const Item_140605840*)(pLast), (Item_140605840*)(pTo));
            nSize = nCountR;
        }
    }
};
struct Element_1406045A0
{
    InPlaceArray<Item_140605840, 8> tItems;   // 0x000
    void* pValue;                             // 0x198
    Element_1406045A0(const Element_1406045A0&) = default;
    Element_1406045A0(Element_1406045A0&&) = default;
    ~Element_1406045A0() { sub_00000001405A2C50((Array_1405A2C50*)(this)); }
};

struct Element_1406045A0;
Element_1406045A0* sub_00000001406045A0(void*, Element_1406045A0*, Element_1406045A0*, Element_1406045A0*);   // 0x00000001406045A0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1406045A0>
{
public:
    typedef Element_1406045A0 value_type;
    allocator() {}
    Element_1406045A0* allocate(size_t n) { return static_cast<Element_1406045A0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1406045A0), alignof(Element_1406045A0))); }
    void deallocate(Element_1406045A0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1406045A0* std::vector<Element_1406045A0>::_Umove(Element_1406045A0* pFirst, Element_1406045A0* pLast, Element_1406045A0* pTo) { return (Element_1406045A0*)sub_00000001406045A0(nullptr, (Element_1406045A0*)(pFirst), (Element_1406045A0*)(pLast), (Element_1406045A0*)(pTo)); }
template<> __forceinline void std::vector<Element_1406045A0>::_Umove_if_noexcept(Element_1406045A0* pFirst, Element_1406045A0* pLast, Element_1406045A0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1406045A0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1406045A0>::_Change_array(Element_1406045A0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_1406045A0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1406045A0*& pLast = _Mypair._Myval2._Mylast;
    Element_1406045A0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Element_1406045A0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001406042C0
template Element_1406045A0* std::vector<Element_1406045A0>::_Emplace_reallocate<Element_1406045A0>(Element_1406045A0* const pWhere, Element_1406045A0&& tValue);
