#include <new>
#include <string.h>
typedef long long __time64_t;
typedef char* va_list_140279340;
extern "C" void __cdecl __va_start(va_list_140279340*, ...);
#pragma intrinsic(__va_start)

namespace{
__declspec(noinline)
// 0x0000000140279340
static void sub_0000000140279340(void* pA, const char* szFormat, ...)
{
    va_list_140279340 args;
    __va_start(&args, szFormat);
    args = nullptr;   // non-original: stands in for va_end
}
}
struct NullOpt_14027AE60 {};
static const NullOpt_14027AE60 g_tNullOpt = {};
// The game's own optional value: the flag is set before the value is copied.
template <class T, class U> static __forceinline T* Build(T* p, const U& t) { return new (p) T(t); }
template <class T> struct Optional_14027AE60
{
    alignas(T) char aData[sizeof(T)];       // 0x00
    bool bSet;                              // 0x08

    __forceinline void Set() { bSet = true; }
    __forceinline ~Optional_14027AE60() {}
    __forceinline T* Ptr() { return reinterpret_cast<T*>(this); }
    __forceinline T& Get() { return *Ptr(); }
    __forceinline const T& Get() const { return *reinterpret_cast<const T*>(this); }
    __forceinline Optional_14027AE60(NullOpt_14027AE60) : bSet(false) {}
    __forceinline Optional_14027AE60(const T& t) : bSet(true) { Build((T*)aData, t); } };
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Warning_14027B330
{
    int nMinutes;                           // 0x00
    int nMessage;                           // 0x04
};
typedef void* (*AllocFn)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
template <class T> static __forceinline T* AllocateItems(unsigned long long nCount)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn pfAlloc = (AllocFn)(*(void***)pAllocator)[1];
    return (T*)pfAlloc(pAllocator, nCount * sizeof(T), 16);
}
template <class T> static __forceinline void Construct(T* p, const T& t) { new (p) T(t); }
// The game's own vector.
template <class T> struct Vector_14027B330
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline const T* Begin() const { return pData; }
    __forceinline const T* End() const { return pData + nSize; }
    __forceinline Vector_14027B330(const Vector_14027B330& t) : pData(nullptr), nSize(0), nCapacity(0) { Assign(t.Begin(), t.End()); }    __forceinline void Assign(const T* pFirst, const T* pLast)
    {
        const unsigned long long nCount = pLast - pFirst;
        T* pItems = AllocateItems<T>(nCount);
        pData = pItems;
        nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
        for (; pFirst != pLast; ++pFirst, ++pItems)
            Construct(pItems, *pFirst);
        nSize = nCount;
    }
};
struct DesecrateConfig_14027B330
{
    char pad000[0x238];
    Vector_14027B330<Warning_14027B330> aWarnings;   // 0x238
};
__time64_t common_time(__time64_t* pTime);   // 0x00000001414E7F94
DesecrateConfig_14027B330* sub_0000000140279E90(long long nTime, bool* pFound);   // 0x0000000140279E90
// iblis: differs this unit declares it on its own view of the same types

// The warnings that the terror-zone schedule of this moment gives before a zone changes.
// 0x000000014027B330
Optional_14027AE60<Vector_14027B330<Warning_14027B330>> sub_000000014027B330()
{
    const long long nNow = common_time(nullptr);
    DesecrateConfig_14027B330* pConfig = sub_0000000140279E90(nNow, nullptr);
    if (!pConfig)
    {
        sub_0000000140279340(const_cast<char*>("Desecrate"), "DesecrateGetWarnings - No config found.");
        return g_tNullOpt;
    }
    return pConfig->aWarnings;
}
