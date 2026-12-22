// EnTT 3.6 (MIT): basic_storage<T>::emplace: adds a component to the storage's vector and the entity to its sparse set.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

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

struct Table_1406FDD20;
void sub_00000001406FDD20(void* pUnused, Table_1406FDD20* pTo, const Table_1406FDD20* pFrom);   // 0x00000001406FDD20
struct Table_1406FDD20
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
    unsigned int nUnk1C;                    // 0x1C

    Table_1406FDD20(const Table_1406FDD20& tOther) { sub_00000001406FDD20(nullptr, this, &tOther); }
    Table_1406FDD20(Table_1406FDD20&& tOther);
    Table_1406FDD20& operator=(Table_1406FDD20&& tOther);
    ~Table_1406FDD20();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Table_1406FDD20>
{
public:
    typedef Table_1406FDD20 value_type;
    allocator() {}
    Table_1406FDD20* allocate(size_t n) { return static_cast<Table_1406FDD20*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Table_1406FDD20), alignof(Table_1406FDD20))); }
    void deallocate(Table_1406FDD20* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
Table_1406FDD20* sub_00000001405BB6A0(void* pUnused, Table_1406FDD20* pFirst, Table_1406FDD20* pLast, Table_1406FDD20* pDest);   // 0x00000001405BB6A0
template<> __forceinline Table_1406FDD20* std::vector<Table_1406FDD20>::_Umove(Table_1406FDD20* pFirst, Table_1406FDD20* pLast, Table_1406FDD20* pTo) { return sub_00000001405BB6A0(nullptr, pFirst, pLast, pTo); }
template<> __forceinline void std::vector<Table_1406FDD20>::_Umove_if_noexcept(Table_1406FDD20* pFirst, Table_1406FDD20* pLast, Table_1406FDD20* pTo)
{
    std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal());
}
template<> void std::vector<Table_1406FDD20>::_Change_array(Table_1406FDD20* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001406FF030
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Table_1406FDD20>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Table_1406FDD20* std::vector<Table_1406FDD20>::_Emplace_reallocate<const Table_1406FDD20&>(Table_1406FDD20* const pWhere, const Table_1406FDD20& tValue)
{
    Table_1406FDD20*& pFirst = _Mypair._Myval2._Myfirst;
    Table_1406FDD20*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Table_1406FDD20* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Table_1406FDD20>>::construct(_Getal(), pNew + nWhere, std::forward<const Table_1406FDD20&>(tValue));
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


template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

template Table_1406FDD20&
// 0x00000001406FC3F0
entt::basic_storage<entt::entity, Table_1406FDD20>::emplace<const Table_1406FDD20&>(const entt::entity nEntity, const Table_1406FDD20& tValue);
