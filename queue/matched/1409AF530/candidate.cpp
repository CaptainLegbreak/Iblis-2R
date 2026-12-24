// A compiler-made scalar deleting destructor: releases the object's COM interfaces and closes its event handle,
// then runs the base destructor.
// non-original: D2R/Allocator.h copied here with g_pAllocator of internal linkage, which tells the compiler what
// link-time code generation knew: that no pointer reaches it.
// The game's allocator interface. Every operator new and delete goes through the current allocator; the first use
// installs the default one, which takes aligned blocks from the C runtime heap. Proved by 0x00000001405462D0
// (operator delete) with the vtables at 0x000000014169B820 (DefaultAllocator) and 0x000000014164FF38 (IAllocator),
// whose slot 0 is the compiler-made deleting destructor at 0x00000001405DB460.
#include <new>

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares it this way itself

struct IAllocator
{
    virtual ~IAllocator() {}
    virtual void* Allocate(size_t nSize, size_t nAlignment) = 0;
    virtual void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) = 0;
    virtual int Slot3() = 0;    // the default allocator returns 0; no caller proves what it means yet
    virtual void Free(void* pMemory) = 0;
    virtual size_t GetSize(void* pMemory) = 0;
};

struct DefaultAllocator : IAllocator
{
    void* Allocate(size_t nSize, size_t nAlignment) override;                     // 0x0000000140B42F80
    void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) override;    // 0x0000000140B42FD0
    int Slot3() override;                                                          // 0x0000000140078600
    void Free(void* pMemory) override;                                             // 0x0000000140B430B0
    size_t GetSize(void* pMemory) override;                                        // 0x0000000140B430C0
};

extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;              // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
        g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
    return g_pAllocator;
}

// Sized delete, which the compiler calls from deleting destructors. The image has no out-of-line copy: LTCG
// inlined it everywhere, so a unit's copy is never compared. It checks for null like the unsized one
// (0x1405462D0): the check shows where a deleting destructor calls an out-of-line destructor (0x1400661F0), and
// folds away where an inline destructor has stored through the pointer first.
void operator delete(void* pMemory, size_t nSize) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IUnknown_1409AF530
{
    virtual long QueryInterface(const void* riid, void** ppv);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

template <class T>
inline void SafeRelease_1409AF530(T*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}

struct Base_1409C3AE0
{
    Base_1409C3AE0();
    virtual ~Base_1409C3AE0();   // 0x00000001409C3AE0
};

struct StopResult_1409C3AE0
{
    StopResult_1409C3AE0() {}
    void* p00;
};

struct Object_1409C3AE0;
StopResult_1409C3AE0* GetUnlocked(Object_1409C3AE0* pThis, StopResult_1409C3AE0* pResult);   // 0x00000001409C6810
// iblis: differs it returns through a hidden pointer, declared here as the call passes it

struct Object_1409AF530 : Base_1409C3AE0
{
    char unk08[0x28];
    IUnknown_1409AF530* p30;                // 0x30
    char unk38[8];
    IUnknown_1409AF530* p40;                // 0x40
    void* hEvent;                           // 0x48
    char unk50[0x68];
    IUnknown_1409AF530* pB8;                // 0xB8

    Object_1409AF530();
    ~Object_1409AF530() override
    {
        if (p40)
        {
            StopResult_1409C3AE0 tResult;
            GetUnlocked((Object_1409C3AE0*)this, &tResult);
            SafeRelease_1409AF530(p40);
        }
        if (hEvent)
        {
            CloseHandle(hEvent);
            hEvent = nullptr;
        }
        SafeRelease_1409AF530(p30);
        SafeRelease_1409AF530(pB8);
    }
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1409AF530::Object_1409AF530() {}

// 0x00000001409AF530 thunk vdtor:Object_1409AF530
