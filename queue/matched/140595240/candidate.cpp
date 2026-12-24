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

// An array with room for N elements in place.
template <int nBytes, unsigned long long N> struct InPlaceArray
{
    void* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bInPlace : 1;     // 0x10, bit 63
    alignas(8) char aBuffer[nBytes]; // 0x18

    InPlaceArray()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = N;
        bInPlace = 1;
    }
};
struct Record_1405622B0
{
    InPlaceArray<0x48, 4> tItems;        // 0x00
    void* pNext;                         // 0x60
    unsigned int nHash = 0x811C9DC5;     // 0x68
    int nCount;                          // 0x6C
};

struct Element_1405288B0;
void sub_00000001405288B0(Element_1405288B0*, Element_1405288B0*);   // 0x00000001405288B0
struct Record_1405622B0;
void sub_0000000140558C40(void*, Record_1405622B0*, const Record_1405622B0*);   // 0x0000000140558C40
struct Element_1405622B0;
Element_1405622B0* sub_00000001405622B0(void*, Element_1405622B0*, Element_1405622B0*, Element_1405622B0*);   // 0x00000001405622B0
struct Vector_140562220;
void sub_0000000140562220(Vector_140562220*, Element_1405288B0*, unsigned long long, unsigned long long);   // 0x0000000140562220
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405622B0>
{
public:
    typedef Record_1405622B0 value_type;
    allocator() {}
    Record_1405622B0* allocate(size_t n) { return static_cast<Record_1405622B0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_1405622B0), alignof(Record_1405622B0))); }
    void deallocate(Record_1405622B0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline void std::_Destroy_range<std::allocator<Record_1405622B0>>(Record_1405622B0* pFirst, Record_1405622B0* const pLast, std::allocator<Record_1405622B0>&) { sub_00000001405288B0((Element_1405288B0*)(pFirst), (Element_1405288B0*)(pLast)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405622B0>>::construct<Record_1405622B0, const Record_1405622B0&>(std::allocator<Record_1405622B0>& tAllocator, Record_1405622B0* const pWhere, const Record_1405622B0& tValue) { sub_0000000140558C40(nullptr, (Record_1405622B0*)(pWhere), (const Record_1405622B0*)(&tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405622B0>>::construct<Record_1405622B0, Record_1405622B0&>(std::allocator<Record_1405622B0>& tAllocator, Record_1405622B0* const pWhere, Record_1405622B0& tValue) { sub_0000000140558C40(nullptr, (Record_1405622B0*)(pWhere), (const Record_1405622B0*)(&tValue)); }
template<> __forceinline Record_1405622B0* std::vector<Record_1405622B0>::_Umove(Record_1405622B0* pFirst, Record_1405622B0* pLast, Record_1405622B0* pTo) { return (Record_1405622B0*)sub_00000001405622B0(nullptr, (Element_1405622B0*)(pFirst), (Element_1405622B0*)(pLast), (Element_1405622B0*)(pTo)); }
template<> __forceinline void std::vector<Record_1405622B0>::_Umove_if_noexcept(Record_1405622B0* pFirst, Record_1405622B0* pLast, Record_1405622B0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1405622B0>::_Change_array(Record_1405622B0* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140562220((Vector_140562220*)(this), (Element_1405288B0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_1405622B0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140595240
template Record_1405622B0* std::vector<Record_1405622B0>::_Emplace_reallocate<>(Record_1405622B0* const pWhere);
