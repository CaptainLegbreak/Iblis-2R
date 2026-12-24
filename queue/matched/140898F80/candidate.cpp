// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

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

// A list with room for two entries inside; the capacity's top bit says that the local buffer is in use.
struct SmallList_140898F80
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned char aBuffer[0x270];           // 0x18

    SmallList_140898F80() : pData(aBuffer), nSize(0), nCapacity(2 | 0x8000000000000000) {}
    SmallList_140898F80(const SmallList_140898F80& tOther);
    SmallList_140898F80(SmallList_140898F80&& tOther);
    ~SmallList_140898F80();
};
struct List_140898F80
{
    SmallList_140898F80 tEntries;           // 0x000
    bool bEnabled = true;                   // 0x288
};

struct Entry_140548600;
void sub_0000000140548600(Entry_140548600*, Entry_140548600*);   // 0x0000000140548600
struct List_1408540B0;
void sub_00000001408540B0(void* pAllocator, List_1408540B0* pThis, const List_1408540B0* pOther);   // 0x00000001408540B0
struct Record_140858350;
Record_140858350* sub_0000000140858350_MoveRange(void*, Record_140858350*, Record_140858350*, Record_140858350*);   // 0x0000000140858350
struct Element_140846C60;
struct Vector_140846C60;
void sub_0000000140846C60(Vector_140846C60*, Element_140846C60*, unsigned long long, unsigned long long);   // 0x0000000140846C60
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<List_140898F80>
{
public:
    typedef List_140898F80 value_type;
    allocator() {}
    List_140898F80* allocate(size_t n) { return static_cast<List_140898F80*>(sub_000000014066C7B0()->Allocate(n * sizeof(List_140898F80), alignof(List_140898F80))); }
    void deallocate(List_140898F80* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<List_140898F80>>(List_140898F80* pFirst, List_140898F80* const pLast, std::allocator<List_140898F80>&) { sub_0000000140548600((Entry_140548600*)(pFirst), (Entry_140548600*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<List_140898F80>>::construct<List_140898F80, const List_140898F80&>(std::allocator<List_140898F80>& tAllocator, List_140898F80* const pWhere, const List_140898F80& tValue) { sub_00000001408540B0(nullptr, (List_1408540B0*)((List_1408540B0*)(pWhere)), (const List_1408540B0*)((const List_1408540B0*)(&tValue))); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<List_140898F80>>::construct<List_140898F80, List_140898F80&>(std::allocator<List_140898F80>& tAllocator, List_140898F80* const pWhere, List_140898F80& tValue) { sub_00000001408540B0(nullptr, (List_1408540B0*)((List_1408540B0*)(pWhere)), (const List_1408540B0*)((const List_1408540B0*)(&tValue))); }
template<> __forceinline List_140898F80* std::vector<List_140898F80>::_Umove(List_140898F80* pFirst, List_140898F80* pLast, List_140898F80* pTo) { return (List_140898F80*)sub_0000000140858350_MoveRange(nullptr, (Record_140858350*)(pFirst), (Record_140858350*)(pLast), (Record_140858350*)(pTo)); }
template<> __forceinline void std::vector<List_140898F80>::_Umove_if_noexcept(List_140898F80* pFirst, List_140898F80* pLast, List_140898F80* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<List_140898F80>::_Change_array(List_140898F80* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140846C60((Vector_140846C60*)(this), (Element_140846C60*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<List_140898F80>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140898F80
template List_140898F80* std::vector<List_140898F80>::_Emplace_reallocate<>(List_140898F80* const pWhere);
