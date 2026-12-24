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

struct Object_14068CC20
{
    void* aData[34];

    Object_14068CC20(const Object_14068CC20& tOther);   // 0x000000014068CC20
};
struct Object_140172870;
Object_140172870* sub_0000000140172870(Object_140172870*, Object_140172870*);   // 0x0000000140172870
struct Object_140172910;
void sub_0000000140172910(Object_140172910*);   // 0x0000000140172910
struct Object_14068EDA0
{
    void* aData[34];

    Object_14068EDA0(const Object_14068EDA0& tOther) { new ((void*)this) Object_14068CC20(reinterpret_cast<const Object_14068CC20&>(tOther)); }
    Object_14068EDA0(Object_14068EDA0&& tOther) { sub_0000000140172870((Object_140172870*)(this), (Object_140172870*)(&tOther)); }
    Object_14068EDA0& operator=(Object_14068EDA0&& tOther);
    ~Object_14068EDA0() { sub_0000000140172910((Object_140172910*)(this)); }
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_14068EDA0>
{
public:
    typedef Object_14068EDA0 value_type;
    Object_14068EDA0* allocate(size_t n) { return static_cast<Object_14068EDA0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Object_14068EDA0), alignof(Object_14068EDA0))); }
    void deallocate(Object_14068EDA0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Object_14068EDA0* std::vector<Object_14068EDA0>::_Umove(Object_14068EDA0* pFirst, Object_14068EDA0* pLast, Object_14068EDA0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Object_14068EDA0>::_Umove_if_noexcept(Object_14068EDA0* pFirst, Object_14068EDA0* pLast, Object_14068EDA0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Object_14068EDA0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Object_14068EDA0>::_Change_array(Object_14068EDA0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Object_14068EDA0*& pFirst = _Mypair._Myval2._Myfirst;
    Object_14068EDA0*& pLast = _Mypair._Myval2._Mylast;
    Object_14068EDA0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Object_14068EDA0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014068EDA0
template Object_14068EDA0* std::vector<Object_14068EDA0>::_Emplace_reallocate<Object_14068EDA0>(Object_14068EDA0* const pWhere, Object_14068EDA0&& tValue);
