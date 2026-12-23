#include <new>

struct Allocator_140CC6100
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141796620[];   // 0x0000000141796620
struct Object_140CBE440
{
    Object_140CBE440(void* pArg1, void* pArg2);   // 0x0000000140CBE440
};

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140CC6100
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Object_140CC6100
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0xAD0 - 0x8];
    String_140CC6100 tAD0;                  // 0xAD0
    int nAF8;                               // 0xAF8
    int nAFC;                               // 0xAFC
    bool bB00;                              // 0xB00
    char unk0xB01[0xB04 - 0xB01];
    int nB04;                               // 0xB04
    int nB08;                               // 0xB08
    char unk0xB0C[0xB10 - 0xB0C];
};
#pragma pack(pop)

inline Object_140CC6100* Construct_140CC6100(Object_140CC6100* pThis, void* pFirst, void* pSecond)
{
    ((void*)new (pThis) Object_140CBE440(pFirst, pSecond));
    pThis->pVtbl = g_0000000141796620;
    pThis->tAD0.Init();
    pThis->nAF8 = 2;
    pThis->nAFC = 3;
    pThis->bB00 = false;
    pThis->nB04 = 0;
    pThis->nB08 = 0;
    return pThis;
}

// Allocates the 0xB10-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CC6100
Object_140CC6100* sub_0000000140CC6100(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CC6100*>((char*)&g_0000000141A87F18)->Alloc(0xB10, 4);
    return pMemory ? Construct_140CC6100((Object_140CC6100*)pMemory, pFirst, pSecond) : 0;
}
