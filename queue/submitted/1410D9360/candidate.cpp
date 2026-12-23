// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#include <new>

typedef void* (*AllocHook_141099CC0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_141099CC0 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_141099CC0(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct __declspec(novtable) Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C
    __forceinline Shared_0000000140614050() { Count().store(0, std::memory_order_relaxed); n0C = 0; }

    __forceinline std::atomic<int>& Count() { return *(std::atomic<int>*)&nRefs; }
    __forceinline void AddRef() { ++Count(); }
    __forceinline bool Drop() { const int n = Count()--; return n == 1; }
    __forceinline void Kill() { Destroy(0); Free_141099CC0(this); }
};

// Holds a counted object.
template <class T>
struct Ref_141099CC0
{
    T* pShared;                             // 0x00

    __forceinline Ref_141099CC0(T* p) : pShared(p)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_141099CC0(const Ref_141099CC0& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~Ref_141099CC0()
    {
        T* const p = pShared;
        if (p && p->Drop())
            pShared->Kill();
    }
    __forceinline void Clear()
    {
        T* const pOld = pShared;
        if (!pOld)
            return;
        pShared = nullptr;
        if (pOld->Drop())
            pOld->Kill();
    }
};

// A list of functions to call when the resource changes.
struct CallbackList_14109A160
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    unsigned int volatile nVersion;         // 0x14

    __forceinline CallbackList_14109A160() : pElements(nullptr), nCount(0), nCapacity(0), nLock(0), nVersion(0) {}
};
template <class T>
struct Array_141099CC0
{
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    __forceinline Array_141099CC0() : pData(nullptr), nSize(0), nCapacity(0) {}
};
// What a file of this kind holds: a list of counted objects and one more.
struct Contents_141099CC0
{
    Array_141099CC0<Shared_0000000140614050*> tItems;   // 0x00
    Shared_0000000140614050* pLast;         // 0x10

    __forceinline Contents_141099CC0() : pLast(nullptr) {}
};

__forceinline void* Allocate_141099CC0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}
struct Stream_141099CC0;
struct File_141099CC0;
struct Options_141099CC0;
extern const char g_00000001417BD0B8[];   // 0x00000001417BD0B8
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
struct __declspec(novtable) ResourceBase_141099CC0 : Shared_0000000140614050
{
    __forceinline ResourceBase_141099CC0() { *(const void**)this = g_00000001417BD0B8; }
};
// A resource; other code is told before and after its contents change.
struct __declspec(novtable) Resource_141099CC0 : ResourceBase_141099CC0
{
    virtual bool Read(Stream_141099CC0* pStream, unsigned int* pFlags);
    virtual bool Load(Stream_141099CC0* pStream, const File_141099CC0* pFile, const Options_141099CC0* pOptions);
    int n10;                                // 0x10: read from a global
    Contents_141099CC0 t18;                 // 0x18
    CallbackList_14109A160 tBefore;         // 0x30
    CallbackList_14109A160 tAfter;          // 0x48
    CallbackList_14109A160 t60;             // 0x60
    CallbackList_14109A160 t78;             // 0x78

    __forceinline Resource_141099CC0() : n10(g_0000000141F64F2C) {}
};
__forceinline Resource_141099CC0* New_141099CC0()
{
    void* const pMemory = Allocate_141099CC0(sizeof(Resource_141099CC0), 8);
    return pMemory ? new (pMemory) Resource_141099CC0() : nullptr;
}

// Makes a resource and lets it load a file; null when that fails.
// 0x00000001410D9360
Ref_141099CC0<Resource_141099CC0> sub_00000001410D9360(Stream_141099CC0* pStream, const File_141099CC0* pFile, const Options_141099CC0* pOptions)
{
    Ref_141099CC0<Resource_141099CC0> tNew(New_141099CC0());
    if (tNew.pShared && !tNew.pShared->Load(pStream, pFile, pOptions))
        tNew.Clear();
    return tNew;
}
