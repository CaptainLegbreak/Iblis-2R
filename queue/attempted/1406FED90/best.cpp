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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140647EB0
{
    char unk0x00[0x0C];
    long volatile nRefCount;                // 0x0C
};
struct Ref_140647EB0
{
    Shared_140647EB0* pShared;

    Ref_140647EB0(Ref_140647EB0&& other) : pShared(other.pShared) { other.pShared = nullptr; }
    Ref_140647EB0(const Ref_140647EB0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
};
struct Pair_140647EB0
{
    float fX;
    float fY;
};

struct Quad_140647EB0
{
    float aValues[4];
};

// A description record holding a counted reference.
struct Value_1406FED90
{
    int n00;                                    // 0x00
    Pair_140647EB0 tPair04;                     // 0x04
    int n0C;                                    // 0x0C
    struct Text { const char* pData; unsigned long long nSize; Text(const Text& t) : pData(t.pData), nSize(t.nSize) {} Text() {} } t10;   // 0x10
    unsigned char n20;                          // 0x20
    unsigned char n21;                          // 0x21
    unsigned char n22;                          // 0x22
    unsigned char n23;                          // 0x23
    Quad_140647EB0 tQuad24;                     // 0x24
    int n34;                                    // 0x34
    Pair_140647EB0 tPair38;                     // 0x38
    int n40;                                    // 0x40
    void* p48;                                  // 0x48
    Ref_140647EB0 tRef;                         // 0x50
    int n58;                                    // 0x58

    Value_1406FED90(const Value_1406FED90& other) = default;
    Value_1406FED90(Value_1406FED90&& other) = default;
};

// The body verified for 0x0000000140647EB0, here because the caller was compiled knowing which registers it leaves alone.
// 0x0000000140647EB0
static __declspec(noinline) Value_1406FED90* sub_0000000140647EB0(Value_1406FED90* pThis, const Value_1406FED90& other)
{
    return new (pThis) Value_1406FED90(other);
}
Value_1406FED90* sub_00000001406FF0D0(void* pUnused, Value_1406FED90* pFirst, Value_1406FED90* pLast, Value_1406FED90* pDest);   // 0x00000001406FF0D0
void sub_00000001406F6270(long long* pObject, long long nNew, long long nSize, long long nCapacity);   // 0x00000001406F6270

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Value_1406FED90>
{
public:
    typedef Value_1406FED90 value_type;
    allocator() {}
    Value_1406FED90* allocate(size_t n) { return static_cast<Value_1406FED90*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Value_1406FED90), alignof(Value_1406FED90))); }
    void deallocate(Value_1406FED90* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Value_1406FED90>>::construct<Value_1406FED90, Value_1406FED90&>(std::allocator<Value_1406FED90>& tAllocator, Value_1406FED90* const pWhere, Value_1406FED90& tValue) { sub_0000000140647EB0(pWhere, tValue); }
template<> __forceinline Value_1406FED90* std::vector<Value_1406FED90>::_Umove(Value_1406FED90* pFirst, Value_1406FED90* pLast, Value_1406FED90* pTo) { return (Value_1406FED90*)sub_00000001406FF0D0(nullptr, (Value_1406FED90*)(pFirst), (Value_1406FED90*)(pLast), (Value_1406FED90*)(pTo)); }
template<> __forceinline void std::vector<Value_1406FED90>::_Umove_if_noexcept(Value_1406FED90* pFirst, Value_1406FED90* pLast, Value_1406FED90* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Value_1406FED90>::_Change_array(Value_1406FED90* const pNew, const size_t nSize, const size_t nCapacity) { sub_00000001406F6270((long long*)this, (long long)pNew, (long long)nSize, (long long)nCapacity); }
template<> [[noreturn]] void std::vector<Value_1406FED90>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001406FED90
template Value_1406FED90* std::vector<Value_1406FED90>::_Emplace_reallocate<Value_1406FED90>(Value_1406FED90* const pWhere, Value_1406FED90&& tValue);
