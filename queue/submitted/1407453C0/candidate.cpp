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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_1407453C0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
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
        GetAllocator_1407453C0()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014174F6C0[];   // 0x000000014174F6C0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
void sub_0000000140746DE0(void* pMember);   // 0x0000000140746DE0
// iblis: differs the verified definition is the member destructor Array_140746DE0::~Array_140746DE0(); the call here passes the member address as a plain pointer

// A generated message with 2 string fields and an extra member at +0x30.
struct Message_1407453C0
{
    const void* pVtbl;                      // 0x00
    char aMetadata[0x10];                   // 0x08
    ProtoString_1413B9650* pString18;       // 0x18
    ProtoString_1413B9650* pString20;       // 0x20
    char pad28[0x08];                       // 0x28
    char aMember30[0x08];                   // 0x30
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001407453C0
Message_1407453C0* sub_00000001407453C0(Message_1407453C0* pMessage, unsigned int nFlags)
{
    pMessage->pVtbl = g_000000014174F6C0;
    if (pMessage->pString18 != g_0000000141DEAF58)
        delete pMessage->pString18;
    if (pMessage->pString20 != g_0000000141DEAF58)
        delete pMessage->pString20;
    sub_0000000140746DE0(pMessage->aMember30);
    sub_0000000140A7CCF0(pMessage->aMetadata);
    pMessage->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator_1407453C0()->Free(pMessage);
    return pMessage;
}
