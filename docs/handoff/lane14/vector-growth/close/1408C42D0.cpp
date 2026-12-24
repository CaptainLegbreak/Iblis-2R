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

struct Object_1408C5930
{
    void* aData[90];

    Object_1408C5930(const Object_1408C5930& tOther);   // 0x00000001408C5930
};
struct Object_1408B7170;
void sub_00000001408B7170(Object_1408B7170*);   // 0x00000001408B7170
struct Object_1408B70E0
{
    void* aData[90];

    Object_1408B70E0(const Object_1408B70E0& tOther) { new ((void*)this) Object_1408C5930(reinterpret_cast<const Object_1408C5930&>(tOther)); }
    Object_1408B70E0(Object_1408B70E0&& tOther);   // 0x00000001408B70E0
    Object_1408B70E0& operator=(Object_1408B70E0&& tOther);
    ~Object_1408B70E0() { sub_00000001408B7170((Object_1408B7170*)(this)); }
};

struct Holder
{
    T t;
    Holder(const Holder&) = default;
    Holder(Holder&&) = default;
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_1408B70E0>
{
public:
    typedef Object_1408B70E0 value_type;
    allocator() {}
    Object_1408B70E0* allocate(size_t n) { return static_cast<Object_1408B70E0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Object_1408B70E0), alignof(Object_1408B70E0))); }
    void deallocate(Object_1408B70E0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Object_1408B70E0* std::vector<Object_1408B70E0>::_Umove(Object_1408B70E0* pFirst, Object_1408B70E0* pLast, Object_1408B70E0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_1408B70E0>::_Umove_if_noexcept(Object_1408B70E0* pFirst, Object_1408B70E0* pLast, Object_1408B70E0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_1408B70E0>::_Change_array(Object_1408B70E0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Object_1408B70E0*& pFirst = _Mypair._Myval2._Myfirst;
    Object_1408B70E0*& pLast = _Mypair._Myval2._Mylast;
    Object_1408B70E0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Object_1408B70E0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408C42D0
template<> template<> Object_1408B70E0* std::vector<Object_1408B70E0>::_Emplace_reallocate<Object_1408B70E0>(Object_1408B70E0* const pWhere, Object_1408B70E0&& tValue)
{
    Object_1408B70E0*& pFirst = _Mypair._Myval2._Myfirst;
    Object_1408B70E0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Object_1408B70E0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Object_1408B70E0>>::construct(_Getal(), pNew + nWhere, std::forward<Object_1408B70E0>(tValue));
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
