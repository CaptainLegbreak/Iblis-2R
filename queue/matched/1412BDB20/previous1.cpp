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
inline IAllocator* GetAllocator_1412BDB20()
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
        GetAllocator_1412BDB20()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417F5500[];   // 0x00000001417F5500
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_1412BDB20
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1412BDB20()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 string field(s).
struct Message_1412BDB20 : Base_1412BDB20
{
    ProtoString_1413B9650* pString18;   // 0x18
    ProtoString_1413B9650* pString20;   // 0x20
    char aPad28[0x8];
    ProtoString_1413B9650* pString30;   // 0x30

    // Deletes each string that is not the shared empty one.
};

// The scalar deleting destructor, written out: frees the message when bit 0 of nFlags is set.
// 0x00000001412BDB20
Message_1412BDB20* sub_00000001412BDB20(Message_1412BDB20* pMessage, unsigned int nFlags)
{
    pMessage->pVtbl = g_00000001417F5500;
    if (pMessage->pString18 != g_0000000141DEAF58)
        delete pMessage->pString18;
    if (pMessage->pString20 != g_0000000141DEAF58)
        delete pMessage->pString20;
    if (pMessage->pString30 != g_0000000141DEAF58)
        delete pMessage->pString30;
    pMessage->Base_1412BDB20::~Base_1412BDB20();
    if (nFlags & 1)
    {
        GetAllocator_1412BDB20()->Free(pMessage);
    }
    return pMessage;
}
