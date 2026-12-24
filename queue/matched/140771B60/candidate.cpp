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


struct Object_1407683D0;
Object_1407683D0* sub_00000001407683D0(Object_1407683D0* pObject);   // 0x00000001407683D0
struct Buffer_140771880;
Buffer_140771880* sub_0000000140771880(Buffer_140771880* pBuffer);   // 0x0000000140771880

struct Holder_140771B60
{
    Object_1407683D0* p;
    __forceinline void Reset(Object_1407683D0* pNew) { if (p) sub_00000001407683D0(p); p = pNew; }
    __forceinline ~Holder_140771B60() { Reset(nullptr); }
};
struct Data_140771B60
{
    char unk0x00[0x68];
    Holder_140771B60 tHolder;              // 0x68
    char unk0x70[0x10];

    __forceinline ~Data_140771B60() {}
};

struct Object_14076CCD0
{
    char unk0x008[0xF0];

    virtual ~Object_14076CCD0();            // 0x000000014076CCD0
};
struct Object_140771B60 : Object_14076CCD0
{
    Data_140771B60* pData;                  // 0x0F8
    Buffer_140771880* pBuffer;              // 0x100

    Object_140771B60();
    ~Object_140771B60() override
    {
        delete pData;
        if (pBuffer)
            sub_0000000140771880(pBuffer);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140771B60::Object_140771B60() {}

// 0x0000000140771B60 thunk vdtor:Object_140771B60
