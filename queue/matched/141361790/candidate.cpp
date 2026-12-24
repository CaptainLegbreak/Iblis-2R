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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_141361790()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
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
        GetAllocator_141361790()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_000000014171C4F8[];   // 0x000000014171C4F8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// The base message: its unknown-field text is freed unless the capacity is negative, then it leaves the base vtable.
struct Base_141361790
{
    const void* pVtbl;                      // 0x00
    char* pUnknown;                         // 0x08
    long long nUnknownSize;                 // 0x10
    long long nUnknownCapacity;             // 0x18

    ~Base_141361790()
    {
        if (nUnknownCapacity >= 0)
        {
            void* pMemory = pUnknown;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with two string fields.
struct Message_141361790 : Base_141361790
{
    char pad20[0x28];
    ProtoString_14132B2C0* pString48;       // 0x48
    ProtoString_14132B2C0* pString50;       // 0x50

    // Deletes each string that is not the shared empty one.
    ~Message_141361790()
    {
        pVtbl = g_000000014171C4F8;
        if (pString48 != g_0000000141CFBD30)
            delete pString48;
        if (pString50 != g_0000000141CFBD30)
            delete pString50;
    }
};

// The destructor.
// 0x0000000141361790
void sub_0000000141361790(Message_141361790* pMessage)
{
    pMessage->~Message_141361790();
}
