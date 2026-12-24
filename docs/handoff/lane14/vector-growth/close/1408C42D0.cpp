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

struct Object_140854430
{
    void* aData[90];

    Object_140854430(const Object_140854430& tOther);   // 0x0000000140854430
};
struct Object_140845CF0;
void sub_0000000140845CF0(Object_140845CF0*);   // 0x0000000140845CF0
struct Object_140845C60
{
    void* aData[90];

    Object_140845C60(const Object_140845C60& tOther) { new ((void*)this) Object_140854430(reinterpret_cast<const Object_140854430&>(tOther)); }
    Object_140845C60(Object_140845C60&& tOther);   // 0x0000000140845C60
    Object_140845C60& operator=(Object_140845C60&& tOther);
    ~Object_140845C60() { sub_0000000140845CF0((Object_140845CF0*)(this)); }
};

struct Holder
{
    T t;
    Holder(const Holder&) = default;
    Holder(Holder&&) = default;
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_140845C60>
{
public:
    typedef Object_140845C60 value_type;
    allocator() {}
    Object_140845C60* allocate(size_t n) { return static_cast<Object_140845C60*>(sub_000000014066C7B0()->Allocate(n * sizeof(Object_140845C60), alignof(Object_140845C60))); }
    void deallocate(Object_140845C60* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Object_140845C60* std::vector<Object_140845C60>::_Umove(Object_140845C60* pFirst, Object_140845C60* pLast, Object_140845C60* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_140845C60>::_Umove_if_noexcept(Object_140845C60* pFirst, Object_140845C60* pLast, Object_140845C60* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_140845C60>::_Change_array(Object_140845C60* const pNew, const size_t nSize, const size_t nCapacity)
{
    Object_140845C60*& pFirst = _Mypair._Myval2._Myfirst;
    Object_140845C60*& pLast = _Mypair._Myval2._Mylast;
    Object_140845C60*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Object_140845C60>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140852DD0
template<> template<> Object_140845C60* std::vector<Object_140845C60>::_Emplace_reallocate<Object_140845C60>(Object_140845C60* const pWhere, Object_140845C60&& tValue)
{
    Object_140845C60*& pFirst = _Mypair._Myval2._Myfirst;
    Object_140845C60*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Object_140845C60* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Object_140845C60>>::construct(_Getal(), pNew + nWhere, std::forward<Object_140845C60>(tValue));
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
