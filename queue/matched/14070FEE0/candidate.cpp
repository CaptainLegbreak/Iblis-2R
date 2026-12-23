// std::vector<T>::emplace_back with the game's allocator, its growth inlined.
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
struct Registry_1406DC3E0;
Registry_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Array_14070EED0;
void sub_000000014070EED0(Array_14070EED0* pThis, Array_14070EED0* pOther);   // 0x000000014070EED0
// An array with room for 16 elements inside; the capacity's top bit says that the local buffer is in use.
struct SmallArray_14070FEE0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned char aBuffer[0xB80];           // 0x18

    SmallArray_14070FEE0(const SmallArray_14070FEE0& tOther);
    SmallArray_14070FEE0(SmallArray_14070FEE0&& tOther) : pData(aBuffer), nSize(0), nCapacity(16 | 0x8000000000000000)
    {
        sub_000000014070EED0(reinterpret_cast<Array_14070EED0*>(this), reinterpret_cast<Array_14070EED0*>(&tOther));
    }
    ~SmallArray_14070FEE0();
};

struct SmallArray_140710B40;
SmallArray_140710B40* sub_0000000140710B40(void*, const SmallArray_140710B40*, const SmallArray_140710B40*, SmallArray_140710B40*);   // 0x0000000140710B40
struct Element_1407109F0;
void sub_00000001407109F0(void*, const Element_1407109F0*, const Element_1407109F0*, Element_1407109F0*);   // 0x00000001407109F0
struct FullEntry_140710950;
struct Vector_140710950;
void sub_0000000140710950(Vector_140710950*, FullEntry_140710950*, unsigned long long, unsigned long long);   // 0x0000000140710950
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<SmallArray_14070FEE0>
{
public:
    typedef SmallArray_14070FEE0 value_type;
    allocator() {}
    SmallArray_14070FEE0* allocate(size_t n) { return static_cast<SmallArray_14070FEE0*>(reinterpret_cast<IAllocator_14053D7B0*>(sub_00000001406DC3E0())->Allocate(n * sizeof(SmallArray_14070FEE0), alignof(SmallArray_14070FEE0))); }
    void deallocate(SmallArray_14070FEE0* p, size_t) { if (p) reinterpret_cast<IAllocator_14053D7B0*>(sub_00000001406DC3E0())->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// The first argument of these two calls is never read, so the link dropped it: what the original passed isn't known.
template<> __forceinline SmallArray_14070FEE0* std::vector<SmallArray_14070FEE0>::_Umove(SmallArray_14070FEE0* pFirst, SmallArray_14070FEE0* pLast, SmallArray_14070FEE0* pTo) { return (SmallArray_14070FEE0*)sub_0000000140710B40((void*)1, (const SmallArray_140710B40*)(pFirst), (const SmallArray_140710B40*)(pLast), (SmallArray_140710B40*)(pTo)); }
template<> __forceinline void std::vector<SmallArray_14070FEE0>::_Umove_if_noexcept(SmallArray_14070FEE0* pFirst, SmallArray_14070FEE0* pLast, SmallArray_14070FEE0* pTo) { sub_00000001407109F0(nullptr, (const Element_1407109F0*)(pFirst), (const Element_1407109F0*)(pLast), (Element_1407109F0*)(pTo)); }
template<> __forceinline void std::vector<SmallArray_14070FEE0>::_Change_array(SmallArray_14070FEE0* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140710950((Vector_140710950*)(this), (FullEntry_140710950*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<SmallArray_14070FEE0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline SmallArray_14070FEE0* std::vector<SmallArray_14070FEE0>::_Emplace_reallocate<SmallArray_14070FEE0>(SmallArray_14070FEE0* const pWhere, SmallArray_14070FEE0&& tValue)
{
    SmallArray_14070FEE0*& pFirst = _Mypair._Myval2._Myfirst;
    SmallArray_14070FEE0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    SmallArray_14070FEE0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<SmallArray_14070FEE0>>::construct(_Getal(), pNew + nWhere, std::forward<SmallArray_14070FEE0>(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}

template decltype(auto)
// 0x000000014070FEE0
std::vector<SmallArray_14070FEE0>::emplace_back<SmallArray_14070FEE0>(SmallArray_14070FEE0&& tValue);
