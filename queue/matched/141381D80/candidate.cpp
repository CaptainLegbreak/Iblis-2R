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

inline IAllocator* GetAllocator_141381D80()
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
        GetAllocator_141381D80()->Free(pMemory);
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_000000014171F3E8[];   // 0x000000014171F3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Base_141381D80
{
    const void* pVtbl;                      // 0x00
    char* pUnknown;                         // 0x08
    long long nUnknownSize;                 // 0x10
    long long nUnknownCapacity;             // 0x18

    ~Base_141381D80()
    {
        if (nUnknownCapacity >= 0)
        {
            void* pMemory = pUnknown;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pVtbl = g_000000014167F0C8;
    }
};

struct Message_141381D80 : Base_141381D80
{
    char pad20[0x18];                       // 0x20
    ProtoString_14132B2C0* pString38;       // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40

    ~Message_141381D80()
    {
        pVtbl = g_000000014171F3E8;
        if (pString38 != g_0000000141CFBD30)
            delete pString38;
        if (pString40 != g_0000000141CFBD30)
            delete pString40;
    }
};

// 0x0000000141381D80
Message_141381D80* sub_0000000141381D80(Message_141381D80* pMessage, unsigned int nFlags)
{
    pMessage->~Message_141381D80();
    if (nFlags & 1)
        GetAllocator_141381D80()->Free(pMessage);
    return pMessage;
}
