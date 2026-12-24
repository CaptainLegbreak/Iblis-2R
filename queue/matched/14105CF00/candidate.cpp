#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14105CF00(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// A counted object.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08

    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            Free_14105CF00(this);
        }
    }
};
struct Ref_14105CF00
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline ~Ref_14105CF00()
    {
        if (pShared)
            pShared->Release();
    }
};

// Memory that its owner frees.
struct Memory_14105CF00
{
    void* p;                                // 0x00

    __forceinline ~Memory_14105CF00()
    {
        if (p)
        {
            Free_14105CF00(p);
            p = nullptr;
        }
    }
};
struct Buffer_14105CF00
{
    void* p;                                // 0x00

    __forceinline ~Buffer_14105CF00()
    {
        if (p)
            Free_14105CF00(p);
        p = nullptr;
    }
};

// Two pieces of memory, freed in order.
struct Buffers_14105CF00
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    __forceinline ~Buffers_14105CF00()
    {
        if (pFirst)
            Free_14105CF00(pFirst);
        pFirst = nullptr;
        if (pSecond)
            Free_14105CF00(pSecond);
        pSecond = nullptr;
    }
};

struct SmallArray_000000014077F7A0;
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pArray);   // 0x000000014077F7A0
struct Array_14105E250;
void sub_000000014105E250(Array_14105E250* p);   // 0x000000014105E250

struct Items_14105CF00
{
    char a00[0x28];                         // 0x00

    __forceinline ~Items_14105CF00() { sub_000000014077F7A0((SmallArray_000000014077F7A0*)this); }
};
// Memory whose address carries its distance from a multiple of 16.
struct Stream_14105CF00
{
    unsigned long long nData;               // 0x00
    Items_14105CF00 tItems;                 // 0x08
    unsigned int nCapacity;                 // 0x30
    unsigned int nSize;                     // 0x34

    __forceinline ~Stream_14105CF00()
    {
        if (nCapacity != 0)
        {
            const unsigned long long nOffset = nData & 15;
            void* const pMemory = (void*)(nData - nOffset);
            if (pMemory)
            {
                Free_14105CF00(pMemory);
                nData = nOffset;
            }
            nCapacity = 0;
        }
        nSize = 0;
    }
};
struct Part_14105CF00
{
    char a00[0x38];                         // 0x00

    __forceinline ~Part_14105CF00() { sub_000000014105E250((Array_14105E250*)this); }
};

// What one evaluation holds while it runs.
struct Context_14105CF00
{
    char a000[0x40];                        // 0x000
    Ref_14105CF00 t040;                     // 0x040
    Ref_14105CF00 t048;                     // 0x048
    char a050[8];
    void* p058;                             // 0x058
    Stream_14105CF00 tStream;               // 0x060
    char a098[0x10];
    Memory_14105CF00 t0A8;                  // 0x0A8
    char a0B0[0x10];
    Part_14105CF00 t0C0;                    // 0x0C0
    Buffers_14105CF00 t0F8;                 // 0x0F8
    char a108[0x10];
    Buffer_14105CF00 t118;                  // 0x118
    char a120[0x18];
    Memory_14105CF00 t138;                  // 0x138
    char a140[0x18];
    Buffers_14105CF00 t158;                 // 0x158
    char a168[0x10];
    Buffer_14105CF00 t178;                  // 0x178

    ~Context_14105CF00();
};

// 0x000000014105CF00
Context_14105CF00::~Context_14105CF00()
{
    if (p058)
    {
        Free_14105CF00(p058);
        p058 = nullptr;
    }
}
