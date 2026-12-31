// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <string.h>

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
struct Pair
{
    int a;
    int b;
    void* c;
    Pair() : a(0), b(0) {}
};
template <class T> struct Zero { T v; Zero() : v(0) {} };
struct Record_14054CED0
{
    unsigned int nEntity = 0xFFFFF;
    void* pOwned;
    Pair tPair;
    WeakRef tFirst;
    void* pValue = nullptr;
    InPlaceArray<0x80, 8> tItems;        // 0x38
};

struct Record_140557170
{
    Record_140557170(const Record_140557170& tOther);   // 0x0000000140557170
};
Record_14054CED0* sub_000000014054CED0(void*, Record_14054CED0*, Record_14054CED0*, Record_14054CED0*);   // 0x000000014054CED0
struct Vector_140534630;
struct Element_14050F580;
void sub_0000000140534630(Vector_140534630*, Element_14050F580*, unsigned long long, unsigned long long);   // 0x0000000140534630
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_14054CED0>
{
public:
    typedef Record_14054CED0 value_type;
    allocator() {}
    Record_14054CED0* allocate(size_t n) { return static_cast<Record_14054CED0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_14054CED0), alignof(Record_14054CED0))); }
    void deallocate(Record_14054CED0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_14054CED0>>::construct<Record_14054CED0>(std::allocator<Record_14054CED0>& tAllocator, Record_14054CED0* const pWhere) { memset(pWhere, 0, sizeof(Record_14054CED0)); new (pWhere) Record_14054CED0; }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_14054CED0>>::construct<Record_14054CED0, const Record_14054CED0&>(std::allocator<Record_14054CED0>& tAllocator, Record_14054CED0* const pWhere, const Record_14054CED0& tValue) { new ((void*)pWhere) Record_140557170(reinterpret_cast<const Record_140557170&>(tValue)); }
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Record_14054CED0>>::construct<Record_14054CED0, Record_14054CED0&>(std::allocator<Record_14054CED0>& tAllocator, Record_14054CED0* const pWhere, Record_14054CED0& tValue) { new ((void*)pWhere) Record_140557170(reinterpret_cast<const Record_140557170&>(tValue)); }
template<> __forceinline Record_14054CED0* std::vector<Record_14054CED0>::_Umove(Record_14054CED0* pFirst, Record_14054CED0* pLast, Record_14054CED0* pTo) { return (Record_14054CED0*)sub_000000014054CED0(nullptr, (Record_14054CED0*)(pFirst), (Record_14054CED0*)(pLast), (Record_14054CED0*)(pTo)); }
template<> __forceinline void std::vector<Record_14054CED0>::_Umove_if_noexcept(Record_14054CED0* pFirst, Record_14054CED0* pLast, Record_14054CED0* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Record_14054CED0>::_Change_array(Record_14054CED0* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140534630((Vector_140534630*)(this), (Element_14050F580*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_14054CED0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014053EE30
template Record_14054CED0* std::vector<Record_14054CED0>::_Emplace_reallocate<>(Record_14054CED0* const pWhere);
