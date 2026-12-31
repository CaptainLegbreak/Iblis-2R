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


// The base, whose vtable is the one left at the end.
struct Base_140771C40
{
    char unk0x08[0x30];                    // 0x08

    virtual ~Base_140771C40() {}
};

// A buffer from the game's allocator.
struct Buffer_140771C40
{
    void* p;                               // 0x00

    __forceinline ~Buffer_140771C40()
    {
        void* const pMemory = p;
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

// An object that owns one buffer. The compiler makes its destructor, which leaves out its own vtable store.
struct Object_140771C40 : Base_140771C40
{
    Buffer_140771C40 tBuffer;              // 0x38

    Object_140771C40();
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140771C40::Object_140771C40() {}

// 0x0000000140771C40 thunk vdtor:Object_140771C40
