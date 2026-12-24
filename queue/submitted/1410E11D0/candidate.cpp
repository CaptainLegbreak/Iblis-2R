#include <atomic>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410E11D0(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// A counted object.
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08

    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            Free_1410E11D0(this);
        }
    }
};
struct Ref_1410E11D0
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline ~Ref_1410E11D0()
    {
        if (pShared)
            pShared->Release();
    }
};

// Memory that its owner frees.
struct Memory_1410E11D0
{
    void* p;                                // 0x00

    __forceinline ~Memory_1410E11D0()
    {
        if (p)
        {
            Free_1410E11D0(p);
            p = nullptr;
        }
    }
};
struct Buffer_1410E11D0
{
    void* p;                                // 0x00

    __forceinline ~Buffer_1410E11D0()
    {
        if (p)
            Free_1410E11D0(p);
        p = nullptr;
    }
};

// Two pieces of memory, freed in order.
struct Buffers_1410E11D0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    __forceinline ~Buffers_1410E11D0()
    {
        if (pFirst)
            Free_1410E11D0(pFirst);
        pFirst = nullptr;
        if (pSecond)
            Free_1410E11D0(pSecond);
        pSecond = nullptr;
    }
};

struct SmallArray_00000001407F08C0;
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pArray);   // 0x00000001407F08C0
struct Array_1410E2520;
void sub_00000001410E2520(Array_1410E2520* p);   // 0x00000001410E2520

struct Items_1410E11D0
{
    char a00[0x28];                         // 0x00

    __forceinline ~Items_1410E11D0() { sub_00000001407F08C0((SmallArray_00000001407F08C0*)this); }
};
// Memory whose address carries its distance from a multiple of 16.
struct Stream_1410E11D0
{
    unsigned long long nData;               // 0x00
    Items_1410E11D0 tItems;                 // 0x08
    unsigned int nCapacity;                 // 0x30
    unsigned int nSize;                     // 0x34

    __forceinline ~Stream_1410E11D0()
    {
        if (nCapacity != 0)
        {
            const unsigned long long nOffset = nData & 15;
            void* const pMemory = (void*)(nData - nOffset);
            if (pMemory)
            {
                Free_1410E11D0(pMemory);
                nData = nOffset;
            }
            nCapacity = 0;
        }
        nSize = 0;
    }
};
struct Part_1410E11D0
{
    char a00[0x38];                         // 0x00

    __forceinline ~Part_1410E11D0() { sub_00000001410E2520((Array_1410E2520*)this); }
};

// What one evaluation holds while it runs.
struct Context_1410E11D0
{
    char a000[0x40];                        // 0x000
    Ref_1410E11D0 t040;                     // 0x040
    Ref_1410E11D0 t048;                     // 0x048
    char a050[8];
    void* p058;                             // 0x058
    Stream_1410E11D0 tStream;               // 0x060
    char a098[0x10];
    Memory_1410E11D0 t0A8;                  // 0x0A8
    char a0B0[0x10];
    Part_1410E11D0 t0C0;                    // 0x0C0
    Buffers_1410E11D0 t0F8;                 // 0x0F8
    char a108[0x10];
    Buffer_1410E11D0 t118;                  // 0x118
    char a120[0x18];
    Memory_1410E11D0 t138;                  // 0x138
    char a140[0x18];
    Buffers_1410E11D0 t158;                 // 0x158
    char a168[0x10];
    Buffer_1410E11D0 t178;                  // 0x178

    ~Context_1410E11D0();
};

// 0x00000001410E11D0
Context_1410E11D0::~Context_1410E11D0()
{
    if (p058)
    {
        Free_1410E11D0(p058);
        p058 = nullptr;
    }
}
