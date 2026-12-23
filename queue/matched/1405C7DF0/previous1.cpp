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

struct Part_1405C7DF0
{
    void* aData[0x318 / 8];

    Part_1405C7DF0(const Part_1405C7DF0& tOther);   // 0x00000001405D1450
    Part_1405C7DF0(Part_1405C7DF0&& tOther);
    ~Part_1405C7DF0();
};
struct RefCount_1405C7DF0
{
    void* pVtbl;                            // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)
struct WeakPtr_1405C7DF0
{
    void* pObject;                          // 0x00
    RefCount_1405C7DF0* pRefCount;          // 0x08

    WeakPtr_1405C7DF0(const WeakPtr_1405C7DF0& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        if (pRefCount)
            _InterlockedExchangeAdd(&pRefCount->nWeaks, 1);
    }
    WeakPtr_1405C7DF0(WeakPtr_1405C7DF0&& tOther);
    ~WeakPtr_1405C7DF0();
};
struct Object_1405C7DF0
{
    Part_1405C7DF0 tPart;                   // 0x000
    WeakPtr_1405C7DF0 tWeak;                // 0x318
};

struct Object_14057D6D0;
Object_14057D6D0* sub_00000001405D10D0(void*, Object_14057D6D0*, Object_14057D6D0*, Object_14057D6D0*);   // 0x00000001405D10D0
struct Record;
void sub_00000001405D1030(void*, const Record*, const Record*, Record*);   // 0x00000001405D1030
struct Element_1405D0FA0;
struct Vector_1405D0FA0;
void sub_00000001405D0FA0(Vector_1405D0FA0*, Element_1405D0FA0*, unsigned long long, unsigned long long);   // 0x00000001405D0FA0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_1405C7DF0>
{
public:
    typedef Object_1405C7DF0 value_type;
    allocator() {}
    Object_1405C7DF0* allocate(size_t n) { return static_cast<Object_1405C7DF0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Object_1405C7DF0), alignof(Object_1405C7DF0))); }
    void deallocate(Object_1405C7DF0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Object_1405C7DF0* std::vector<Object_1405C7DF0>::_Umove(Object_1405C7DF0* pFirst, Object_1405C7DF0* pLast, Object_1405C7DF0* pTo) { return (Object_1405C7DF0*)sub_00000001405D10D0(nullptr, (Object_14057D6D0*)(pFirst), (Object_14057D6D0*)(pLast), (Object_14057D6D0*)(pTo)); }
template<> __forceinline void std::vector<Object_1405C7DF0>::_Umove_if_noexcept(Object_1405C7DF0* pFirst, Object_1405C7DF0* pLast, Object_1405C7DF0* pTo) { sub_00000001405D1030((void*)(this), (const Record*)(pFirst), (const Record*)(pLast), (Record*)(pTo)); }
template<> __forceinline void std::vector<Object_1405C7DF0>::_Change_array(Object_1405C7DF0* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405D0FA0((Vector_1405D0FA0*)(this), (Element_1405D0FA0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Object_1405C7DF0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405C7DF0
template Object_1405C7DF0* std::vector<Object_1405C7DF0>::_Emplace_reallocate<const Object_1405C7DF0&>(Object_1405C7DF0* const pWhere, const Object_1405C7DF0& tValue);
