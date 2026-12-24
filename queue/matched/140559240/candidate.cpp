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

struct Part_140559240
{
    void* aData[0x318 / 8];

    Part_140559240(const Part_140559240& tOther);   // 0x00000001405628A0
    Part_140559240(Part_140559240&& tOther);
    ~Part_140559240();
};
struct RefCount_140559240
{
    void* pVtbl;                            // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)
struct WeakPtr_140559240
{
    void* pObject;                          // 0x00
    RefCount_140559240* pRefCount;          // 0x08

    WeakPtr_140559240(const WeakPtr_140559240& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        if (pRefCount)
            _InterlockedExchangeAdd(&pRefCount->nWeaks, 1);
    }
    WeakPtr_140559240(WeakPtr_140559240&& tOther);
    ~WeakPtr_140559240();
};
struct Object_140559240
{
    Part_140559240 tPart;                   // 0x000
    WeakPtr_140559240 tWeak;                // 0x318
};

struct Object_14050ECC0;
Object_14050ECC0* sub_0000000140562520(void*, Object_14050ECC0*, Object_14050ECC0*, Object_14050ECC0*);   // 0x0000000140562520
struct Record;
void sub_0000000140562480(void*, const Record*, const Record*, Record*);   // 0x0000000140562480
struct Element_1405623F0;
struct Vector_1405623F0;
void sub_00000001405623F0(Vector_1405623F0*, Element_1405623F0*, unsigned long long, unsigned long long);   // 0x00000001405623F0
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Object_140559240>
{
public:
    typedef Object_140559240 value_type;
    allocator() {}
    Object_140559240* allocate(size_t n) { return static_cast<Object_140559240*>(sub_000000014066C7B0()->Allocate(n * sizeof(Object_140559240), alignof(Object_140559240))); }
    void deallocate(Object_140559240* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Object_140559240* std::vector<Object_140559240>::_Umove(Object_140559240* pFirst, Object_140559240* pLast, Object_140559240* pTo) { return (Object_140559240*)sub_0000000140562520(nullptr, (Object_14050ECC0*)(pFirst), (Object_14050ECC0*)(pLast), (Object_14050ECC0*)(pTo)); }
template<> __forceinline void std::vector<Object_140559240>::_Umove_if_noexcept(Object_140559240* pFirst, Object_140559240* pLast, Object_140559240* pTo) { sub_0000000140562480((void*)(this), (const Record*)(pFirst), (const Record*)(pLast), (Record*)(pTo)); }
template<> __forceinline void std::vector<Object_140559240>::_Change_array(Object_140559240* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405623F0((Vector_1405623F0*)(this), (Element_1405623F0*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Object_140559240>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140559240
template Object_140559240* std::vector<Object_140559240>::_Emplace_reallocate<const Object_140559240&>(Object_140559240* const pWhere, const Object_140559240& tValue);
