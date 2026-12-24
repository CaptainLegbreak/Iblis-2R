struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator_141339310()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator_141339310()->Free(pMemory);
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_0000000141719600[];   // 0x0000000141719600
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Message_141336C90;
extern Message_141336C90* SessionInfo_default_instance_;   // 0x0000000141D214A8

struct Owned_141339310
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Base_141339310
{
    const void* pVtbl;                      // 0x00
    char* pUnknown;                         // 0x08
    long long nUnknownSize;                 // 0x10
    long long nUnknownCapacity;             // 0x18

    ~Base_141339310()
    {
        if (nUnknownCapacity >= 0)
        {
            void* pMemory = pUnknown;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pVtbl = g_000000014167F0C8;
    }
};

struct Message_141339310 : Base_141339310
{
    char pad20[0x18];                       // 0x20
    ProtoString_14132B2C0* pString38;       // 0x38
    char pad40[0x08];                       // 0x40
    ProtoString_14132B2C0* pString48;       // 0x48
    char pad50[0x08];                       // 0x50
    Owned_141339310* pOwned58;              // 0x58

    ~Message_141339310()
    {
        pVtbl = g_0000000141719600;
        if (pString38 != g_0000000141CFBD30)
            delete pString38;
        if (pString48 != g_0000000141CFBD30)
            delete pString48;
        if (this != (void*)SessionInfo_default_instance_)
        {
            if (pOwned58)
                pOwned58->DeletingDestructor(1);
        }
    }
};

// 0x0000000141339310
void sub_0000000141339310(Message_141339310* pMessage)
{
    pMessage->~Message_141339310();
}
