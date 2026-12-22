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

struct Array_1401B05F0;
void sub_00000001401B05F0(Array_1401B05F0* pThis, Array_1401B05F0* pOther);   // 0x00000001401B05F0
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
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { sub_00000001401B05F0(reinterpret_cast<Array_1401B05F0*>(this), reinterpret_cast<Array_1401B05F0*>(&tOther)); }
};
struct Material_1408F88A0
{
    void* aData[0x70 / 8];

    Material_1408F88A0(Material_1408F88A0&& tOther);   // 0x00000001408F88A0
    ~Material_1408F88A0();
};
struct Record_1405C0740
{
    int nValue;                       // 0x00
    Material_1408F88A0 tMaterial;     // 0x08
    InPlaceArray<0x1C0, 4> tItems;    // 0x78

    Record_1405C0740(Record_1405C0740&&) = default;
};

struct Element_1408AF5B0;
void sub_00000001405C0740(Element_1408AF5B0*, Element_1408AF5B0*, Element_1408AF5B0*);   // 0x00000001405C0740
struct FullEntry_1405BB550;
struct Vector_1405BB550;
void sub_00000001405BB550(Vector_1405BB550*, FullEntry_1405BB550*, unsigned long long, unsigned long long);   // 0x00000001405BB550
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_1405C0740>
{
public:
    typedef Record_1405C0740 value_type;
    allocator() {}
    Record_1405C0740* allocate(size_t n) { return static_cast<Record_1405C0740*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Record_1405C0740), alignof(Record_1405C0740))); }
    void deallocate(Record_1405C0740* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_1405C0740* std::vector<Record_1405C0740>::_Umove(Record_1405C0740* pFirst, Record_1405C0740* pLast, Record_1405C0740* pTo) { sub_00000001405C0740((Element_1408AF5B0*)(pFirst), (Element_1408AF5B0*)(pLast), (Element_1408AF5B0*)(pTo)); return nullptr; }
template<> __forceinline void std::vector<Record_1405C0740>::_Umove_if_noexcept(Record_1405C0740* pFirst, Record_1405C0740* pLast, Record_1405C0740* pTo) { _Umove(pFirst, pLast, pTo); }
template<> __forceinline void std::vector<Record_1405C0740>::_Change_array(Record_1405C0740* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001405BB550((Vector_1405BB550*)(this), (FullEntry_1405BB550*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_1405C0740>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405B6390
template Record_1405C0740* std::vector<Record_1405C0740>::_Emplace_reallocate<Record_1405C0740>(Record_1405C0740* const pWhere, Record_1405C0740&& tValue);
