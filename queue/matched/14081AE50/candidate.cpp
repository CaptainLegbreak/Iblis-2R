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
inline IAllocator* GetAllocator_14081AE50()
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
        GetAllocator_14081AE50()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141758678[];   // 0x0000000141758678
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_14081AE50
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_14081AE50()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 4 string field(s).
struct Message_14081AE50 : Base_14081AE50
{
    ProtoString_1413B9650* pString18;   // 0x18
    ProtoString_1413B9650* pString20;   // 0x20
    ProtoString_1413B9650* pString28;   // 0x28
    ProtoString_1413B9650* pString30;   // 0x30

    // Deletes each string that is not the shared empty one.
};

// The scalar deleting destructor, written out: frees the message when bit 0 of nFlags is set.
// 0x000000014081AE50
Message_14081AE50* sub_000000014081AE50(Message_14081AE50* pMessage, unsigned int nFlags)
{
    pMessage->pVtbl = g_0000000141758678;
    if (pMessage->pString18 != g_0000000141DEAF58)
        delete pMessage->pString18;
    if (pMessage->pString20 != g_0000000141DEAF58)
        delete pMessage->pString20;
    if (pMessage->pString28 != g_0000000141DEAF58)
        delete pMessage->pString28;
    if (pMessage->pString30 != g_0000000141DEAF58)
        delete pMessage->pString30;
    pMessage->Base_14081AE50::~Base_14081AE50();
    if (nFlags & 1)
    {
        GetAllocator_14081AE50()->Free(pMessage);
    }
    return pMessage;
}
