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
inline IAllocator* GetAllocator_1406D56C0()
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
        GetAllocator_1406D56C0()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_0000000141662B08[];   // 0x0000000141662B08
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
void sub_00000001406D70E0(void* pMember);   // 0x00000001406D70E0
// iblis: differs the verified definition is the member destructor Array_1406D70E0::~Array_1406D70E0(); the call here passes the member address as a plain pointer

// A generated message with 2 string fields and an extra member at +0x30.
struct Message_1406D56C0
{
    const void* pVtbl;                      // 0x00
    char aMetadata[0x10];                   // 0x08
    ProtoString_14132B2C0* pString18;       // 0x18
    ProtoString_14132B2C0* pString20;       // 0x20
    char pad28[0x08];                       // 0x28
    char aMember30[0x08];                   // 0x30
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001406D56C0
Message_1406D56C0* sub_00000001406D56C0(Message_1406D56C0* pMessage, unsigned int nFlags)
{
    pMessage->pVtbl = g_0000000141662B08;
    if (pMessage->pString18 != g_0000000141CFBD30)
        delete pMessage->pString18;
    if (pMessage->pString20 != g_0000000141CFBD30)
        delete pMessage->pString20;
    sub_00000001406D70E0(pMessage->aMember30);
    sub_0000000140A02FE0(pMessage->aMetadata);
    pMessage->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator_1406D56C0()->Free(pMessage);
    return pMessage;
}
