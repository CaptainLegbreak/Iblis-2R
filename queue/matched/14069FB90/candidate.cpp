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

struct Array_140208280;
void sub_0000000140208280(Array_140208280*, Array_140208280*);   // 0x0000000140208280
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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
        T* const pNew = static_cast<T*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(T), 16));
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
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { sub_0000000140208280((Array_140208280*)(this), (Array_140208280*)(&tOther)); }
    InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()
    {
        
        const T* const& pData_ = tOther.pData;
        const T* pLast = pData_ + tOther.nSize;
        const T* pFirst = pData_;
        unsigned long long nCount = pLast - pFirst;
        if (nCount)
        {
            T* pTo = pData;
            if (nCount > N)
            {
                pTo = static_cast<T*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(T), 16));
                pData = pTo;
                nCapacity = nCount;
                bInPlace = 0;
            }
            Copy(pFirst, pLast, pTo);
            nSize = nCount;
        }
    }
};
struct Record_1406A0680
{
    InPlaceArray<int, 4> tItems;   // 0x00
    Record_1406A0680(const Record_1406A0680&) = default;
    Record_1406A0680(Record_1406A0680&&) = default;
    ~Record_1406A0680();
};

struct Element_140528A30;
void sub_0000000140528A30(Element_140528A30*, Element_140528A30*);   // 0x0000000140528A30
struct Record_1406A0680;
Record_1406A0680* sub_00000001406A0680_MoveRange(void*, Record_1406A0680*, Record_1406A0680*, Record_1406A0680*);   // 0x00000001406A0680
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1406A0680>
{
public:
    typedef Record_1406A0680 value_type;
    allocator() {}
    Record_1406A0680* allocate(size_t n) { return static_cast<Record_1406A0680*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1406A0680), alignof(Record_1406A0680))); }
    void deallocate(Record_1406A0680* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_1406A0680>>(Record_1406A0680* pFirst, Record_1406A0680* const pLast, std::allocator<Record_1406A0680>&) { sub_0000000140528A30((Element_140528A30*)(pFirst), (Element_140528A30*)(pLast)); }
template<> __forceinline Record_1406A0680* std::vector<Record_1406A0680>::_Umove(Record_1406A0680* pFirst, Record_1406A0680* pLast, Record_1406A0680* pTo) { return (Record_1406A0680*)sub_00000001406A0680_MoveRange(nullptr, (Record_1406A0680*)(pFirst), (Record_1406A0680*)(pLast), (Record_1406A0680*)(pTo)); }
template<> __forceinline void std::vector<Record_1406A0680>::_Umove_if_noexcept(Record_1406A0680* pFirst, Record_1406A0680* pLast, Record_1406A0680* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Record_1406A0680>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Record_1406A0680>::_Change_array(Record_1406A0680* const pNew, const size_t nSize, const size_t nCapacity)
{
    Record_1406A0680*& pFirst = _Mypair._Myval2._Myfirst;
    Record_1406A0680*& pLast = _Mypair._Myval2._Mylast;
    Record_1406A0680*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Record_1406A0680>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014069FB90
template Record_1406A0680* std::vector<Record_1406A0680>::_Emplace_reallocate<Record_1406A0680>(Record_1406A0680* const pWhere, Record_1406A0680&& tValue);
