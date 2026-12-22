// A compiler-made scalar deleting destructor: releases the object's COM interfaces and closes its event handle,
// then runs the base destructor.
// non-original: D2R/Allocator.h copied here with g_pAllocator of internal linkage, which tells the compiler what
// link-time code generation knew: that no pointer reaches it.
// The game's allocator interface. Every operator new and delete goes through the current allocator; the first use
// installs the default one, which takes aligned blocks from the C runtime heap. Proved by 0x00000001405B4DA0
// (operator delete) with the vtables at 0x0000000141788AB8 (DefaultAllocator) and 0x000000014173CBA8 (IAllocator),
// whose slot 0 is the compiler-made deleting destructor at 0x000000014064AC10.
#include <new>

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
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
    void* Allocate(size_t nSize, size_t nAlignment) override;                     // 0x0000000140BBCFD0
    void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) override;    // 0x0000000140BBD020
    int Slot3() override;                                                          // 0x0000000140087430
    void Free(void* pMemory) override;                                             // 0x0000000140BBD100
    size_t GetSize(void* pMemory) override;                                        // 0x0000000140BBD110
};

extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
static IAllocator* g_pAllocator;              // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
        g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
    return g_pAllocator;
}

// Sized delete, which the compiler calls from deleting destructors. The image has no out-of-line copy: LTCG
// inlined it everywhere, so a unit's copy is never compared. It checks for null like the unsized one
// (0x1405B4DA0): the check shows where a deleting destructor calls an out-of-line destructor (0x14006BA10), and
// folds away where an inline destructor has stored through the pointer first.
void operator delete(void* pMemory, size_t nSize) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IUnknown_140A22140
{
    virtual long QueryInterface(const void* riid, void** ppv);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

template <class T>
inline void SafeRelease_140A22140(T*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}

struct Base_140A367D0
{
    Base_140A367D0();
    virtual ~Base_140A367D0();   // 0x0000000140A367D0
};

struct StopResult_140A367D0
{
    StopResult_140A367D0() {}
    void* p00;
};

struct Object_140A367D0;
StopResult_140A367D0* GetUnlocked(Object_140A367D0* pThis, StopResult_140A367D0* pResult);   // 0x0000000140A39500
// iblis: differs it returns through a hidden pointer, declared here as the call passes it

struct Object_140A22140 : Base_140A367D0
{
    char unk08[0x28];
    IUnknown_140A22140* p30;                // 0x30
    char unk38[8];
    IUnknown_140A22140* p40;                // 0x40
    void* hEvent;                           // 0x48
    char unk50[0x68];
    IUnknown_140A22140* pB8;                // 0xB8

    Object_140A22140();
    ~Object_140A22140() override
    {
        if (p40)
        {
            StopResult_140A367D0 tResult;
            GetUnlocked((Object_140A367D0*)this, &tResult);
            SafeRelease_140A22140(p40);
        }
        if (hEvent)
        {
            CloseHandle(hEvent);
            hEvent = nullptr;
        }
        SafeRelease_140A22140(p30);
        SafeRelease_140A22140(pB8);
    }
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140A22140::Object_140A22140() {}

// 0x0000000140A22140 thunk vdtor:Object_140A22140
