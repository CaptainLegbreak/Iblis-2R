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

struct Array_140172CA0;
void sub_0000000140172CA0(Array_140172CA0* pThis, Array_140172CA0* pOther);   // 0x0000000140172CA0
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
    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { sub_0000000140172CA0(reinterpret_cast<Array_140172CA0*>(this), reinterpret_cast<Array_140172CA0*>(&tOther)); }
};
struct Material_1408874B0
{
    void* aData[0x70 / 8];

    Material_1408874B0(Material_1408874B0&& tOther);   // 0x00000001408874B0
    ~Material_1408874B0();
};
struct Record_140551CD0
{
    int nValue;                       // 0x00
    Material_1408874B0 tMaterial;     // 0x08
    InPlaceArray<0x1C0, 4> tItems;    // 0x78

    Record_140551CD0(Record_140551CD0&&) = default;
};

struct Element_14083E1B0;
void sub_0000000140551CD0(Element_14083E1B0*, Element_14083E1B0*, Element_14083E1B0*);   // 0x0000000140551CD0
struct FullEntry_14054CA80;
struct Vector_14054CA80;
void sub_000000014054CA80(Vector_14054CA80*, FullEntry_14054CA80*, unsigned long long, unsigned long long);   // 0x000000014054CA80
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Record_140551CD0>
{
public:
    typedef Record_140551CD0 value_type;
    allocator() {}
    Record_140551CD0* allocate(size_t n) { return static_cast<Record_140551CD0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Record_140551CD0), alignof(Record_140551CD0))); }
    void deallocate(Record_140551CD0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Record_140551CD0* std::vector<Record_140551CD0>::_Umove(Record_140551CD0* pFirst, Record_140551CD0* pLast, Record_140551CD0* pTo) { sub_0000000140551CD0((Element_14083E1B0*)(pFirst), (Element_14083E1B0*)(pLast), (Element_14083E1B0*)(pTo)); return nullptr; }
template<> __forceinline void std::vector<Record_140551CD0>::_Umove_if_noexcept(Record_140551CD0* pFirst, Record_140551CD0* pLast, Record_140551CD0* pTo) { _Umove(pFirst, pLast, pTo); }
template<> __forceinline void std::vector<Record_140551CD0>::_Change_array(Record_140551CD0* const pNew, const size_t nSize, const size_t nCapacity) { sub_000000014054CA80((Vector_14054CA80*)(this), (FullEntry_14054CA80*)(pNew), (unsigned long long)(nSize), (unsigned long long)(nCapacity)); }
template<> [[noreturn]] void std::vector<Record_140551CD0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001405478C0
template Record_140551CD0* std::vector<Record_140551CD0>::_Emplace_reallocate<Record_140551CD0>(Record_140551CD0* const pWhere, Record_140551CD0&& tValue);
