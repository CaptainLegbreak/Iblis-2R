struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator_1413C7760()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct ProtoString_1413B9650
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator_1413C7760()->Free(pMemory);
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001418062C0[];   // 0x00000001418062C0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_0000000141E106B8;   // 0x0000000141E106B8

struct Owned_1413C7760
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Base_1413C7760
{
    const void* pVtbl;                      // 0x00
    char* pUnknown;                         // 0x08
    long long nUnknownSize;                 // 0x10
    long long nUnknownCapacity;             // 0x18

    ~Base_1413C7760()
    {
        if (nUnknownCapacity >= 0)
        {
            void* pMemory = pUnknown;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pVtbl = g_000000014176C5F0;
    }
};

struct Message_1413C7760 : Base_1413C7760
{
    char pad20[0x18];                       // 0x20
    ProtoString_1413B9650* pString38;       // 0x38
    char pad40[0x08];                       // 0x40
    ProtoString_1413B9650* pString48;       // 0x48
    char pad50[0x08];                       // 0x50
    Owned_1413C7760* pOwned58;              // 0x58

    ~Message_1413C7760()
    {
        pVtbl = g_00000001418062C0;
        if (pString38 != g_0000000141DEAF58)
            delete pString38;
        if (pString48 != g_0000000141DEAF58)
            delete pString48;
        if (this != g_0000000141E106B8)
        {
            if (pOwned58)
                pOwned58->DeletingDestructor(1);
        }
    }
};

// 0x00000001413C7760
void sub_00000001413C7760(Message_1413C7760* pMessage)
{
    pMessage->~Message_1413C7760();
}
