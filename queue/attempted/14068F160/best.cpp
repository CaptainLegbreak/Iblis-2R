// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1405D8500
{
    char unk0x00[0x0C];
    long volatile nRefCount;                // 0x0C
};
struct Ref_1405D8500
{
    Shared_1405D8500* pShared;

    Ref_1405D8500(Ref_1405D8500&& other) : pShared(other.pShared) { other.pShared = nullptr; }
    Ref_1405D8500(const Ref_1405D8500& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
};
struct Pair_1405D8500
{
    float fX;
    float fY;
};

struct Quad_1405D8500
{
    float aValues[4];
};

// A description record holding a counted reference.
struct Value_14068F160
{
    int n00;                                    // 0x00
    Pair_1405D8500 tPair04;                     // 0x04
    int n0C;                                    // 0x0C
    struct Text { const char* pData; unsigned long long nSize; Text(const Text& t) : pData(t.pData), nSize(t.nSize) {} Text() {} } t10;   // 0x10
    unsigned char n20;                          // 0x20
    unsigned char n21;                          // 0x21
    unsigned char n22;                          // 0x22
    unsigned char n23;                          // 0x23
    Quad_1405D8500 tQuad24;                     // 0x24
    int n34;                                    // 0x34
    Pair_1405D8500 tPair38;                     // 0x38
    int n40;                                    // 0x40
    void* p48;                                  // 0x48
    Ref_1405D8500 tRef;                         // 0x50
    int n58;                                    // 0x58

    Value_14068F160(const Value_14068F160& other) = default;
    Value_14068F160(Value_14068F160&& other) = default;
};

// The body verified for 0x00000001405D8500, here because the caller was compiled knowing which registers it leaves alone.
// 0x00000001405D8500
static __declspec(noinline) Value_14068F160* sub_00000001405D8500(Value_14068F160* pThis, const Value_14068F160& other)
{
    return new (pThis) Value_14068F160(other);
}
Value_14068F160* sub_000000014068F4A0(void* pUnused, Value_14068F160* pFirst, Value_14068F160* pLast, Value_14068F160* pDest);   // 0x000000014068F4A0
void sub_0000000140686640(long long* pObject, long long nNew, long long nSize, long long nCapacity);   // 0x0000000140686640

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Value_14068F160>
{
public:
    typedef Value_14068F160 value_type;
    allocator() {}
    Value_14068F160* allocate(size_t n) { return static_cast<Value_14068F160*>(sub_000000014066C7B0()->Allocate(n * sizeof(Value_14068F160), alignof(Value_14068F160))); }
    void deallocate(Value_14068F160* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Value_14068F160>>::construct<Value_14068F160, Value_14068F160&>(std::allocator<Value_14068F160>& tAllocator, Value_14068F160* const pWhere, Value_14068F160& tValue) { sub_00000001405D8500(pWhere, tValue); }
template<> __forceinline Value_14068F160* std::vector<Value_14068F160>::_Umove(Value_14068F160* pFirst, Value_14068F160* pLast, Value_14068F160* pTo) { return (Value_14068F160*)sub_000000014068F4A0(nullptr, (Value_14068F160*)(pFirst), (Value_14068F160*)(pLast), (Value_14068F160*)(pTo)); }
template<> __forceinline void std::vector<Value_14068F160>::_Umove_if_noexcept(Value_14068F160* pFirst, Value_14068F160* pLast, Value_14068F160* pTo) { std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Value_14068F160>::_Change_array(Value_14068F160* const pNew, const size_t nSize, const size_t nCapacity) { sub_0000000140686640((long long*)this, (long long)pNew, (long long)nSize, (long long)nCapacity); }
template<> [[noreturn]] void std::vector<Value_14068F160>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x000000014068F160
template Value_14068F160* std::vector<Value_14068F160>::_Emplace_reallocate<Value_14068F160>(Value_14068F160* const pWhere, Value_14068F160&& tValue);
