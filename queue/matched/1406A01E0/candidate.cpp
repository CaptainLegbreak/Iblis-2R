// std::vector<T>::emplace_back with the game's allocator, its growth inlined.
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
struct Registry_14066C7B0;
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Array_14069F1D0;
void sub_000000014069F1D0(Array_14069F1D0* pThis, Array_14069F1D0* pOther);   // 0x000000014069F1D0
// An array with room for 16 elements inside; the capacity's top bit says that the local buffer is in use.
struct SmallArray_1406A01E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned char aBuffer[0xB80];           // 0x18

    SmallArray_1406A01E0(const SmallArray_1406A01E0& tOther);
    SmallArray_1406A01E0(SmallArray_1406A01E0&& tOther) : pData(aBuffer), nSize(0), nCapacity(16 | 0x8000000000000000)
    {
        sub_000000014069F1D0(reinterpret_cast<Array_14069F1D0*>(this), reinterpret_cast<Array_14069F1D0*>(&tOther));
    }
    ~SmallArray_1406A01E0();
};

struct SmallArray_1406A0E40;
SmallArray_1406A0E40* sub_00000001406A0E40(void*, const SmallArray_1406A0E40*, const SmallArray_1406A0E40*, SmallArray_1406A0E40*);   // 0x00000001406A0E40
struct Element_1406A0CF0;
void sub_00000001406A0CF0(void*, const Element_1406A0CF0*, const Element_1406A0CF0*, Element_1406A0CF0*);   // 0x00000001406A0CF0
struct FullEntry_1406A0C50;
struct Vector_1406A0C50;
void sub_00000001406A0C50(Vector_1406A0C50*, FullEntry_1406A0C50*, unsigned long long, unsigned long long);   // 0x00000001406A0C50
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<SmallArray_1406A01E0>
{
public:
    typedef SmallArray_1406A01E0 value_type;
    allocator() {}
    SmallArray_1406A01E0* allocate(size_t n) { return static_cast<SmallArray_1406A01E0*>(reinterpret_cast<IAllocator_1404CEF10*>(sub_000000014066C7B0())->Allocate(n * sizeof(SmallArray_1406A01E0), alignof(SmallArray_1406A01E0))); }
    void deallocate(SmallArray_1406A01E0* p, size_t) { if (p) reinterpret_cast<IAllocator_1404CEF10*>(sub_000000014066C7B0())->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// The first argument of these two calls is never read, so the link dropped it: what the original passed isn't known.
template<> __forceinline SmallArray_1406A01E0* std::vector<SmallArray_1406A01E0>::_Umove(SmallArray_1406A01E0* pFirst, SmallArray_1406A01E0* pLast, SmallArray_1406A01E0* pTo) { return (SmallArray_1406A01E0*)sub_00000001406A0E40(nullptr, (const SmallArray_1406A0E40*)(pFirst), (const SmallArray_1406A0E40*)(pLast), (SmallArray_1406A0E40*)(pTo)); }
template<> __forceinline void std::vector<SmallArray_1406A01E0>::_Umove_if_noexcept(SmallArray_1406A01E0* pFirst, SmallArray_1406A01E0* pLast, SmallArray_1406A01E0* pTo) { sub_00000001406A0CF0(nullptr, (const Element_1406A0CF0*)(pFirst), (const Element_1406A0CF0*)(pLast), (Element_1406A0CF0*)(pTo)); }
template<> __forceinline void std::vector<SmallArray_1406A01E0>::_Change_array(SmallArray_1406A01E0* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001406A0C50((Vector_1406A0C50*)(this), (FullEntry_1406A0C50*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<SmallArray_1406A01E0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline SmallArray_1406A01E0* std::vector<SmallArray_1406A01E0>::_Emplace_reallocate<SmallArray_1406A01E0>(SmallArray_1406A01E0* const pWhere, SmallArray_1406A01E0&& tValue)
{
    SmallArray_1406A01E0*& pFirst = _Mypair._Myval2._Myfirst;
    SmallArray_1406A01E0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    SmallArray_1406A01E0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<SmallArray_1406A01E0>>::construct(_Getal(), pNew + nWhere, std::forward<SmallArray_1406A01E0>(tValue));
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
// 0x00000001406A01E0
std::vector<SmallArray_1406A01E0>::emplace_back<SmallArray_1406A01E0>(SmallArray_1406A01E0&& tValue);
