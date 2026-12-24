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

struct Object_1408544C0
{
    void* aData[46];

    Object_1408544C0(const Object_1408544C0& tOther);   // 0x00000001408544C0
};
struct Object_140845B40
{
    void* aData[46];

    Object_140845B40(const Object_140845B40& tOther) { new ((void*)this) Object_1408544C0(reinterpret_cast<const Object_1408544C0&>(tOther)); }
    Object_140845B40(Object_140845B40&& tOther);   // 0x0000000140845B40
    Object_140845B40& operator=(Object_140845B40&& tOther);
    ~Object_140845B40();
};

struct Element_14084E3D0;
void sub_000000014084E3D0(Element_14084E3D0*, Element_14084E3D0*);   // 0x000000014084E3D0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_140845B40>
{
public:
    typedef Object_140845B40 value_type;
    allocator() {}
    Object_140845B40* allocate(size_t n) { return static_cast<Object_140845B40*>(sub_000000014066C7B0()->Allocate(n * sizeof(Object_140845B40), alignof(Object_140845B40))); }
    void deallocate(Object_140845B40* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Object_140845B40>>(Object_140845B40* pFirst, Object_140845B40* const pLast, std::allocator<Object_140845B40>&) { sub_000000014084E3D0((Element_14084E3D0*)(pFirst), (Element_14084E3D0*)(pLast)); }
template<> __forceinline Object_140845B40* std::vector<Object_140845B40>::_Umove(Object_140845B40* pFirst, Object_140845B40* pLast, Object_140845B40* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_140845B40>::_Umove_if_noexcept(Object_140845B40* pFirst, Object_140845B40* pLast, Object_140845B40* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_140845B40>::_Change_array(Object_140845B40* const pNew, const size_t nSize, const size_t nCapacity)
{
    Object_140845B40*& pFirst = _Mypair._Myval2._Myfirst;
    Object_140845B40*& pLast = _Mypair._Myval2._Mylast;
    Object_140845B40*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Object_140845B40>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140852BB0
template Object_140845B40* std::vector<Object_140845B40>::_Emplace_reallocate<Object_140845B40>(Object_140845B40* const pWhere, Object_140845B40&& tValue);
