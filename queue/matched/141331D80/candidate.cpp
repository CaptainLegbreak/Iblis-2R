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


struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141331D80
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141331D80()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_141331D80;
struct IProvider;
// non-original: internal linkage for the same reason; the helper only keeps it from being taken for a constant.
static IProvider* default_instance_;   // 0x0000000141D21410
void SetDefault_141331D80(IProvider* p) { default_instance_ = p; }

struct Message_141331D80
{
    virtual ~Message_141331D80();
};
// The unsized delete: takes the current allocator first, then checks for null.
__forceinline void Free_141331D80(void* pMemory)
{
    GetAllocator();
    if (pMemory)
        g_pAllocator->Free(pMemory);
}
struct RepeatedField_141331D80
{
    void* pElements;                        // 0x00
    char unk0x08[8];

    __forceinline ~RepeatedField_141331D80() { Free_141331D80(pElements); }
};
struct Base_141331D80
{
    virtual ~Base_141331D80() {}
};
struct Object_141331D80 : Base_141331D80
{
    String_141331D80 tUnknownFields;        // 0x08
    char unk0x030[8];
    RepeatedField_141331D80 t038;           // 0x38
    char unk0x048[8];
    RepeatedField_141331D80 t050;           // 0x50
    Message_141331D80* pMessage;            // 0x60

    Object_141331D80();
    ~Object_141331D80() override { SharedDtor(); }
    __forceinline void SharedDtor()
    {
        if ((void*)this == default_instance_)
            return;
        delete pMessage;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141331D80::Object_141331D80() {}

// 0x0000000141331D80 thunk vdtor:Object_141331D80
