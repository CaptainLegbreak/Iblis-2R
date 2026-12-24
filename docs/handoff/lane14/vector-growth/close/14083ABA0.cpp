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

struct Object_14059E590;
Object_14059E590* sub_000000014059E590(Object_14059E590*, Object_14059E590*);   // 0x000000014059E590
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
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { ; }
    InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()
    {
        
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
            Copy(pFirst, pLast, pTo);
            nSize = nCount;
        }
    }
};
struct Block { float a[20]; };
struct alignas(16) Object_14059E590_
{
    Block tBlock;                     // 0x00
    InPlaceArray<void*, 1> tItems;    // 0x50
    void* pValue;                     // 0x70
    bool bFirst;                      // 0x78
    bool bSecond;                     // 0x79
    Object_14059E590_(const Object_14059E590_&) = default;
    Object_14059E590_(Object_14059E590_&& tOther);
    ~Object_14059E590_();
};

struct Element_1405B6E30;
void sub_00000001405B6E30(Element_1405B6E30*, Element_1405B6E30*);   // 0x00000001405B6E30
Object_14059E590* sub_000000014059E590(Object_14059E590*, Object_14059E590*);   // 0x000000014059E590
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_14059E590_>
{
public:
    typedef Object_14059E590_ value_type;
    allocator() {}
    Object_14059E590_* allocate(size_t n) { return static_cast<Object_14059E590_*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Object_14059E590_), alignof(Object_14059E590_))); }
    void deallocate(Object_14059E590_* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Object_14059E590_>>(Object_14059E590_* pFirst, Object_14059E590_* const pLast, std::allocator<Object_14059E590_>&) { sub_00000001405B6E30((Element_1405B6E30*)(pFirst), (Element_1405B6E30*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Object_14059E590_>>::construct<Object_14059E590_, Object_14059E590_>(std::allocator<Object_14059E590_>& tAllocator, Object_14059E590_* const pWhere, Object_14059E590_&& tValue) { sub_000000014059E590((Object_14059E590*)(pWhere), (Object_14059E590*)(&tValue)); }
template<> __forceinline Object_14059E590_* std::vector<Object_14059E590_>::_Umove(Object_14059E590_* pFirst, Object_14059E590_* pLast, Object_14059E590_* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_14059E590_>::_Umove_if_noexcept(Object_14059E590_* pFirst, Object_14059E590_* pLast, Object_14059E590_* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Object_14059E590_>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Object_14059E590_>::_Change_array(Object_14059E590_* const pNew, const size_t nSize, const size_t nCapacity)
{
    Object_14059E590_*& pFirst = _Mypair._Myval2._Myfirst;
    Object_14059E590_*& pLast = _Mypair._Myval2._Mylast;
    Object_14059E590_*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Object_14059E590_>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014083ABA0
template Object_14059E590_* std::vector<Object_14059E590_>::_Emplace_reallocate<Object_14059E590_>(Object_14059E590_* const pWhere, Object_14059E590_&& tValue);
