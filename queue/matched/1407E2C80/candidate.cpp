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


struct Object_1407D94F0;
Object_1407D94F0* sub_00000001407D94F0(Object_1407D94F0* pObject);   // 0x00000001407D94F0
struct Buffer_1407E29A0;
Buffer_1407E29A0* sub_00000001407E29A0(Buffer_1407E29A0* pBuffer);   // 0x00000001407E29A0

struct Holder_1407E2C80
{
    Object_1407D94F0* p;
    __forceinline void Reset(Object_1407D94F0* pNew) { if (p) sub_00000001407D94F0(p); p = pNew; }
    __forceinline ~Holder_1407E2C80() { Reset(nullptr); }
};
struct Data_1407E2C80
{
    char unk0x00[0x68];
    Holder_1407E2C80 tHolder;              // 0x68
    char unk0x70[0x10];

    __forceinline ~Data_1407E2C80() {}
};

struct Object_1407DDDF0
{
    char unk0x008[0xF0];

    virtual ~Object_1407DDDF0();            // 0x00000001407DDDF0
};
struct Object_1407E2C80 : Object_1407DDDF0
{
    Data_1407E2C80* pData;                  // 0x0F8
    Buffer_1407E29A0* pBuffer;              // 0x100

    Object_1407E2C80();
    ~Object_1407E2C80() override
    {
        delete pData;
        if (pBuffer)
            sub_00000001407E29A0(pBuffer);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1407E2C80::Object_1407E2C80() {}

// 0x00000001407E2C80 thunk vdtor:Object_1407E2C80
