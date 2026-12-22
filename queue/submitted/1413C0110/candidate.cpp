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


struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1413C0110
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1413C0110()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1413C0110;
struct IProvider;
// non-original: internal linkage for the same reason; the helper only keeps it from being taken for a constant.
static IProvider* default_instance_;   // 0x0000000141E10620
void SetDefault_1413C0110(IProvider* p) { default_instance_ = p; }

struct Message_1413C0110
{
    virtual ~Message_1413C0110();
};
// The unsized delete: takes the current allocator first, then checks for null.
__forceinline void Free_1413C0110(void* pMemory)
{
    GetAllocator();
    if (pMemory)
        g_pAllocator->Free(pMemory);
}
struct RepeatedField_1413C0110
{
    void* pElements;                        // 0x00
    char unk0x08[8];

    __forceinline ~RepeatedField_1413C0110() { Free_1413C0110(pElements); }
};
struct Base_1413C0110
{
    virtual ~Base_1413C0110() {}
};
struct Object_1413C0110 : Base_1413C0110
{
    String_1413C0110 tUnknownFields;        // 0x08
    char unk0x030[8];
    RepeatedField_1413C0110 t038;           // 0x38
    char unk0x048[8];
    RepeatedField_1413C0110 t050;           // 0x50
    Message_1413C0110* pMessage;            // 0x60

    Object_1413C0110();
    ~Object_1413C0110() override { SharedDtor(); }
    __forceinline void SharedDtor()
    {
        if ((void*)this == default_instance_)
            return;
        delete pMessage;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1413C0110::Object_1413C0110() {}

// 0x00000001413C0110 thunk vdtor:Object_1413C0110
