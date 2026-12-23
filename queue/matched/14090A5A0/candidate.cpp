// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

// A list with room for two entries inside; the capacity's top bit says that the local buffer is in use.
struct SmallList_14090A5A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned char aBuffer[0x270];           // 0x18

    SmallList_14090A5A0() : pData(aBuffer), nSize(0), nCapacity(2 | 0x8000000000000000) {}
    SmallList_14090A5A0(const SmallList_14090A5A0& tOther);
    SmallList_14090A5A0(SmallList_14090A5A0&& tOther);
    ~SmallList_14090A5A0();
};
struct List_14090A5A0
{
    SmallList_14090A5A0 tEntries;           // 0x000
    bool bEnabled = true;                   // 0x288
};

struct Entry_1405B70D0;
void sub_00000001405B70D0(Entry_1405B70D0*, Entry_1405B70D0*);   // 0x00000001405B70D0
struct List_1408C55B0;
void sub_00000001408C55B0(void* pAllocator, List_1408C55B0* pThis, const List_1408C55B0* pOther);   // 0x00000001408C55B0
struct Record_1408C9850;
Record_1408C9850* sub_00000001408C9850_MoveRange(void*, Record_1408C9850*, Record_1408C9850*, Record_1408C9850*);   // 0x00000001408C9850
struct Element_1408B8160;
struct Vector_1408B8160;
void sub_00000001408B8160(Vector_1408B8160*, Element_1408B8160*, unsigned long long, unsigned long long);   // 0x00000001408B8160
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<List_14090A5A0>
{
public:
    typedef List_14090A5A0 value_type;
    allocator() {}
    List_14090A5A0* allocate(size_t n) { return static_cast<List_14090A5A0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(List_14090A5A0), alignof(List_14090A5A0))); }
    void deallocate(List_14090A5A0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<List_14090A5A0>>(List_14090A5A0* pFirst, List_14090A5A0* const pLast, std::allocator<List_14090A5A0>&) { sub_00000001405B70D0((Entry_1405B70D0*)(pFirst), (Entry_1405B70D0*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<List_14090A5A0>>::construct<List_14090A5A0, const List_14090A5A0&>(std::allocator<List_14090A5A0>& tAllocator, List_14090A5A0* const pWhere, const List_14090A5A0& tValue) { sub_00000001408C55B0(nullptr, (List_1408C55B0*)((List_1408C55B0*)(pWhere)), (const List_1408C55B0*)((const List_1408C55B0*)(&tValue))); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<List_14090A5A0>>::construct<List_14090A5A0, List_14090A5A0&>(std::allocator<List_14090A5A0>& tAllocator, List_14090A5A0* const pWhere, List_14090A5A0& tValue) { sub_00000001408C55B0(nullptr, (List_1408C55B0*)((List_1408C55B0*)(pWhere)), (const List_1408C55B0*)((const List_1408C55B0*)(&tValue))); }
template<> __forceinline List_14090A5A0* std::vector<List_14090A5A0>::_Umove(List_14090A5A0* pFirst, List_14090A5A0* pLast, List_14090A5A0* pTo) { return (List_14090A5A0*)sub_00000001408C9850_MoveRange(nullptr, (Record_1408C9850*)(pFirst), (Record_1408C9850*)(pLast), (Record_1408C9850*)(pTo)); }
template<> __forceinline void std::vector<List_14090A5A0>::_Umove_if_noexcept(List_14090A5A0* pFirst, List_14090A5A0* pLast, List_14090A5A0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<List_14090A5A0>::_Change_array(List_14090A5A0* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001408B8160((Vector_1408B8160*)(this), (Element_1408B8160*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<List_14090A5A0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014090A5A0
template List_14090A5A0* std::vector<List_14090A5A0>::_Emplace_reallocate<>(List_14090A5A0* const pWhere);
