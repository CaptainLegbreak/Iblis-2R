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

struct Table_14068E1E0;
void sub_000000014068E1E0(void* pUnused, Table_14068E1E0* pTo, const Table_14068E1E0* pFrom);   // 0x000000014068E1E0
struct Table_14068E1E0
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
    unsigned int nUnk1C;                    // 0x1C

    Table_14068E1E0(const Table_14068E1E0& tOther) { sub_000000014068E1E0(nullptr, this, &tOther); }
    Table_14068E1E0(Table_14068E1E0&& tOther);
    Table_14068E1E0& operator=(Table_14068E1E0&& tOther);
    ~Table_14068E1E0();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Table_14068E1E0>
{
public:
    typedef Table_14068E1E0 value_type;
    allocator() {}
    Table_14068E1E0* allocate(size_t n) { return static_cast<Table_14068E1E0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Table_14068E1E0), alignof(Table_14068E1E0))); }
    void deallocate(Table_14068E1E0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
struct Table_14068E0F0;
Table_14068E0F0* sub_000000014054CBD0(void* pUnused, Table_14068E0F0* pFirst, Table_14068E0F0* pLast, Table_14068E0F0* pDest);   // 0x000000014054CBD0
template<> __forceinline Table_14068E1E0* std::vector<Table_14068E1E0>::_Umove(Table_14068E1E0* pFirst, Table_14068E1E0* pLast, Table_14068E1E0* pTo) { return (Table_14068E1E0*)sub_000000014054CBD0(nullptr, (Table_14068E0F0*)pFirst, (Table_14068E0F0*)pLast, (Table_14068E0F0*)pTo); }
template<> __forceinline void std::vector<Table_14068E1E0>::_Umove_if_noexcept(Table_14068E1E0* pFirst, Table_14068E1E0* pLast, Table_14068E1E0* pTo)
{
    std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal());
}
template<> void std::vector<Table_14068E1E0>::_Change_array(Table_14068E1E0* const pNew, const size_t nSize, const size_t nCapacity);   // 0x000000014068F400
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Table_14068E1E0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Table_14068E1E0* std::vector<Table_14068E1E0>::_Emplace_reallocate<const Table_14068E1E0&>(Table_14068E1E0* const pWhere, const Table_14068E1E0& tValue)
{
    Table_14068E1E0*& pFirst = _Mypair._Myval2._Myfirst;
    Table_14068E1E0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Table_14068E1E0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Table_14068E1E0>>::construct(_Getal(), pNew + nWhere, std::forward<const Table_14068E1E0&>(tValue));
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

template Table_14068E1E0&
// 0x000000014068C910
entt::basic_storage<entt::entity, Table_14068E1E0>::emplace<const Table_14068E1E0&>(const entt::entity nEntity, const Table_14068E1E0& tValue);
