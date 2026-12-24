// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#include <new>

typedef void* (*AllocHook_1410159F0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1410159F0 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410159F0(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct __declspec(novtable) Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C
    __forceinline Shared_00000001405A5060() { Count().store(0, std::memory_order_relaxed); n0C = 0; }

    __forceinline std::atomic<int>& Count() { return *(std::atomic<int>*)&nRefs; }
    __forceinline void AddRef() { ++Count(); }
    __forceinline bool Drop() { const int n = Count()--; return n == 1; }
    __forceinline void Kill() { Destroy(0); Free_1410159F0(this); }
};

// Holds a counted object.
template <class T>
struct Ref_1410159F0
{
    T* pShared;                             // 0x00

    __forceinline Ref_1410159F0(T* p) : pShared(p)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_1410159F0(const Ref_1410159F0& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~Ref_1410159F0()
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
struct CallbackList_141015E90
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    unsigned int volatile nVersion;         // 0x14

    __forceinline CallbackList_141015E90() : pElements(nullptr), nCount(0), nCapacity(0), nLock(0), nVersion(0) {}
};
template <class T>
struct Array_1410159F0
{
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    __forceinline Array_1410159F0() : pData(nullptr), nSize(0), nCapacity(0) {}
};
// What a file of this kind holds: a list of counted objects and one more.
struct Contents_1410159F0
{
    Array_1410159F0<Shared_00000001405A5060*> tItems;   // 0x00
    Shared_00000001405A5060* pLast;         // 0x10

    __forceinline Contents_1410159F0() : pLast(nullptr) {}
};

__forceinline void* Allocate_1410159F0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
struct Stream_1410159F0;
struct File_1410159F0;
struct Options_1410159F0;
extern const char g_00000001416CFAE0[];   // 0x00000001416CFAE0
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
struct __declspec(novtable) ResourceBase_1410159F0 : Shared_00000001405A5060
{
    __forceinline ResourceBase_1410159F0() { *(const void**)this = g_00000001416CFAE0; }
};
// A resource; other code is told before and after its contents change.
struct __declspec(novtable) Resource_1410159F0 : ResourceBase_1410159F0
{
    virtual bool Read(Stream_1410159F0* pStream, unsigned int* pFlags);
    virtual bool Load(Stream_1410159F0* pStream, const File_1410159F0* pFile, const Options_1410159F0* pOptions);
    int n10;                                // 0x10: read from a global
    Contents_1410159F0 t18;                 // 0x18
    CallbackList_141015E90 tBefore;         // 0x30
    CallbackList_141015E90 tAfter;          // 0x48
    CallbackList_141015E90 t60;             // 0x60
    CallbackList_141015E90 t78;             // 0x78

    __forceinline Resource_1410159F0() : n10(g_0000000141E75CBC) {}
};
__forceinline Resource_1410159F0* New_1410159F0()
{
    void* const pMemory = Allocate_1410159F0(sizeof(Resource_1410159F0), 8);
    return pMemory ? new (pMemory) Resource_1410159F0() : nullptr;
}

// Makes a resource and lets it load a file; null when that fails.
// 0x0000000141055090
Ref_1410159F0<Resource_1410159F0> sub_0000000141055090(Stream_1410159F0* pStream, const File_1410159F0* pFile, const Options_1410159F0* pOptions)
{
    Ref_1410159F0<Resource_1410159F0> tNew(New_1410159F0());
    if (tNew.pShared && !tNew.pShared->Load(pStream, pFile, pOptions))
        tNew.Clear();
    return tNew;
}
