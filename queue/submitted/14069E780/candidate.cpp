// EnTT 3.6 (MIT): basic_storage<T>::emplace: adds a component to the storage's vector and the entity to its sparse set.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140685E70;
void sub_0000000140686440(Element_140685E70* pTo, const Element_140685E70* pFrom);   // 0x0000000140686440
void sub_00000001406863A0(Element_140685E70* pArray);   // 0x00000001406863A0
void sub_00000001406A0490(void* pUnused, Element_140685E70* pFirst, Element_140685E70* pLast, Element_140685E70* pTo);   // 0x00000001406A0490
struct Entry_00000001406A0600;
Entry_00000001406A0600* sub_00000001406A0600(void* pUnused, const Entry_00000001406A0600* pFirst, const Entry_00000001406A0600* pLast, Entry_00000001406A0600* pDest);   // 0x00000001406A0600
struct Vector_1406899A0;
void sub_00000001406A03F0(Vector_1406899A0* pVector, Element_140685E70* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001406A03F0

struct Array_14069E780
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_14069E780() : pData(nullptr), nSize(0), nCapacity(0) {}
    Array_14069E780(Array_14069E780&& tOther) : pData(nullptr), nSize(0), nCapacity(0)
    {
        sub_0000000140686440(reinterpret_cast<Element_140685E70*>(this), reinterpret_cast<const Element_140685E70*>(&tOther));
    }
    Array_14069E780& operator=(Array_14069E780&& tOther);
    ~Array_14069E780() { sub_00000001406863A0(reinterpret_cast<Element_140685E70*>(this)); }
};
struct Component_14069E780
{
    Array_14069E780 tItems;                 // 0x00
    float fValue;                           // 0x18
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14069E780>
{
public:
    typedef Component_14069E780 value_type;
    allocator() {}
    Component_14069E780* allocate(size_t n) { return static_cast<Component_14069E780*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14069E780), alignof(Component_14069E780))); }
    void deallocate(Component_14069E780* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_14069E780* std::vector<Component_14069E780>::_Umove(Component_14069E780* pFirst, Component_14069E780* pLast, Component_14069E780* pTo)
{
    return reinterpret_cast<Component_14069E780*>(sub_00000001406A0600(nullptr, reinterpret_cast<const Entry_00000001406A0600*>(pFirst), reinterpret_cast<const Entry_00000001406A0600*>(pLast), reinterpret_cast<Entry_00000001406A0600*>(pTo)));
}
template<> __forceinline void std::vector<Component_14069E780>::_Umove_if_noexcept(Component_14069E780* pFirst, Component_14069E780* pLast, Component_14069E780* pTo)
{
    sub_00000001406A0490(nullptr, reinterpret_cast<Element_140685E70*>(pFirst), reinterpret_cast<Element_140685E70*>(pLast), reinterpret_cast<Element_140685E70*>(pTo));
}
template<> __forceinline void std::vector<Component_14069E780>::_Change_array(Component_14069E780* const pNew, const size_t nSize, const size_t nCapacity)
{
    sub_00000001406A03F0(reinterpret_cast<Vector_1406899A0*>(this), reinterpret_cast<Element_140685E70*>(pNew), nSize, nCapacity);
}
template<> [[noreturn]] void std::vector<Component_14069E780>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Component_14069E780* std::vector<Component_14069E780>::_Emplace_reallocate<Component_14069E780>(Component_14069E780* const pWhere, Component_14069E780&& tValue)
{
    Component_14069E780*& pFirst = _Mypair._Myval2._Myfirst;
    Component_14069E780*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    size_t const& nOldSizeR = nOldSize;
    const size_t nNewSize = nOldSizeR + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_14069E780* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_14069E780>>::construct(_Getal(), pNew + nWhere, std::forward<Component_14069E780>(tValue));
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


template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

template Component_14069E780&
// 0x000000014069E780
entt::basic_storage<entt::entity, Component_14069E780>::emplace<>(const entt::entity nEntity);
