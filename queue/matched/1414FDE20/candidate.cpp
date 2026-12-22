// Destructor: releases two shared references, clears two flags, frees three buffers (each through the engine
// allocator unless its storage is borrowed), releases two more shared references, then restores both base vtables.
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_000000014171B3F0[];   // 0x000000014171B3F0
extern const char g_000000014175FD70[];   // 0x000000014175FD70

class RefCount_000000014006BF60
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

// A shared reference: the object and its reference count.
struct SharedRef_1414FDE20
{
    void* pObject;                              // 0x00
    RefCount_000000014006BF60* pRefCount;       // 0x08

    __forceinline ~SharedRef_1414FDE20()
    {
        RefCount_000000014006BF60* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_14136E610
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    __forceinline ~Buffer_14136E610()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A flag that is cleared when its owner goes away.
struct Flag_1414FDE20
{
    bool bSet;

    __forceinline ~Flag_1414FDE20() { bSet = false; }
};

struct FirstBase_1414FDE20
{
    const void* pVtbl;                      // 0x00

    __forceinline ~FirstBase_1414FDE20() { pVtbl = g_000000014175FD70; }
};

struct SecondBase_1414FDE20
{
    const void* pVtbl;                      // 0x08

    __forceinline ~SecondBase_1414FDE20() { pVtbl = g_000000014171B3F0; }
};

struct Object_1414FDE20 : FirstBase_1414FDE20, SecondBase_1414FDE20
{
    SharedRef_1414FDE20 tRef10;             // 0x10
    SharedRef_1414FDE20 tRef20;             // 0x20
    Buffer_14136E610 tBuffer30;             // 0x30
    char unk0x48[0x58 - 0x48];
    Buffer_14136E610 tBuffer58;             // 0x58
    char unk0x70[0x80 - 0x70];
    Buffer_14136E610 tBuffer80;             // 0x80
    char unk0x98[0xC0 - 0x98];
    Flag_1414FDE20 tFlagC0;                 // 0xC0
    char unk0xC1[0xD0 - 0xC1];
    Flag_1414FDE20 tFlagD0;                 // 0xD0
    char unk0xD1[0xD8 - 0xD1];
    SharedRef_1414FDE20 tRefD8;             // 0xD8
    char unk0xE8[0xF0 - 0xE8];
    SharedRef_1414FDE20 tRefF0;             // 0xF0

    ~Object_1414FDE20();
};

// 0x00000001414FDE20
Object_1414FDE20::~Object_1414FDE20()
{
}
