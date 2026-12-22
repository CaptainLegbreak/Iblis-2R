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
struct WeakRef
{
    void* pObject;
    void* pRefCount;
    WeakRef() : pObject(nullptr), pRefCount(nullptr) {}
};
struct Owned
{
    void* p;
    Owned()  {}
};
struct Pair { int a; int b = 0; void* c; };
template <class T> struct Zero { T v; Zero() : v(0) {} };
struct Record_1405BB9A0
{
    unsigned int nEntity = 0xFFFFF;
    void* pOwned;
    Pair tPair;
    WeakRef tFirst;
    void* pValue = nullptr;
    InPlaceArray<0x80, 8> tItems;        // 0x38
    Record_1405BB9A0() { nEntity = 0xFFFFF; }
};

struct Record_1405BB9A0;
void sub_00000001405C5D20(Record_1405BB9A0*, const Record_1405BB9A0*);   // 0x00000001405C5D20
Record_1405BB9A0* sub_00000001405BB9A0(void*, Record_1405BB9A0*, Record_1405BB9A0*, Record_1405BB9A0*);   // 0x00000001405BB9A0
struct Vector_1405A2F60;
struct sub_000000014057A290_Element;
void sub_00000001405A2F60(Vector_1405A2F60*, sub_000000014057A290_Element*, unsigned long long, unsigned long long);   // 0x00000001405A2F60
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405BB9A0>
{
public:
    typedef Record_1405BB9A0 value_type;
    allocator() {}
    Record_1405BB9A0* allocate(size_t n) { return static_cast<Record_1405BB9A0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405BB9A0), alignof(Record_1405BB9A0))); }
    void deallocate(Record_1405BB9A0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405BB9A0>>::construct<Record_1405BB9A0, const Record_1405BB9A0&>(std::allocator<Record_1405BB9A0>& tAllocator, Record_1405BB9A0* const pWhere, const Record_1405BB9A0& tValue) { sub_00000001405C5D20(nullptr, (const Record_1405BB9A0*)(pWhere)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_1405BB9A0>>::construct<Record_1405BB9A0, Record_1405BB9A0&>(std::allocator<Record_1405BB9A0>& tAllocator, Record_1405BB9A0* const pWhere, Record_1405BB9A0& tValue) { sub_00000001405C5D20(nullptr, (const Record_1405BB9A0*)(pWhere)); }
template<> __forceinline Record_1405BB9A0* std::vector<Record_1405BB9A0>::_Umove(Record_1405BB9A0* pFirst, Record_1405BB9A0* pLast, Record_1405BB9A0* pTo) { return (Record_1405BB9A0*)sub_00000001405BB9A0((void*)(this), (Record_1405BB9A0*)(pFirst), (Record_1405BB9A0*)(pLast), (Record_1405BB9A0*)(pTo)); }
template<> __forceinline void std::vector<Record_1405BB9A0>::_Umove_if_noexcept(Record_1405BB9A0* pFirst, Record_1405BB9A0* pLast, Record_1405BB9A0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_1405BB9A0>::_Change_array(Record_1405BB9A0* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405A2F60((Vector_1405A2F60*)(this), (sub_000000014057A290_Element*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_1405BB9A0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405AD760
template Record_1405BB9A0* std::vector<Record_1405BB9A0>::_Emplace_reallocate<>(Record_1405BB9A0* const pWhere);
