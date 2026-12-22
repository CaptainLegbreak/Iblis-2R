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

inline IAllocator* GetAllocator_1413F52F0()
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
        GetAllocator_1413F52F0()->Free(pMemory);
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141809C48[];   // 0x0000000141809C48
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Base_1413F52F0
{
    const void* pVtbl;                      // 0x00
    char* pUnknown;                         // 0x08
    long long nUnknownSize;                 // 0x10
    long long nUnknownCapacity;             // 0x18

    ~Base_1413F52F0()
    {
        if (nUnknownCapacity >= 0)
        {
            void* pMemory = pUnknown;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pVtbl = g_000000014176C5F0;
    }
};

struct Message_1413F52F0 : Base_1413F52F0
{
    char pad20[0x18];                       // 0x20
    ProtoString_1413B9650* pString38;       // 0x38
    ProtoString_1413B9650* pString40;       // 0x40

    ~Message_1413F52F0()
    {
        pVtbl = g_0000000141809C48;
        if (pString38 != g_0000000141DEAF58)
            delete pString38;
        if (pString40 != g_0000000141DEAF58)
            delete pString40;
    }
};

// 0x00000001413F52F0
Message_1413F52F0* sub_00000001413F52F0(Message_1413F52F0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1413F52F0();
    if (nFlags & 1)
        GetAllocator_1413F52F0()->Free(pMessage);
    return pMessage;
}
