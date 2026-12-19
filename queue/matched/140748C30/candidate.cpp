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
inline IAllocator* GetAllocator_140748C30()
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
        GetAllocator_140748C30()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014174FBE8[];   // 0x000000014174FBE8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_140748C30
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_140748C30()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 3 string field(s).
struct Message_140748C30 : Base_140748C30
{
    ProtoString_1413B9650* pString18;   // 0x18
    char aPad20[0x8];
    ProtoString_1413B9650* pString28;   // 0x28
    ProtoString_1413B9650* pString30;   // 0x30

    // Deletes each string that is not the shared empty one.
    ~Message_140748C30()
    {
        pVtbl = g_000000014174FBE8;
        if (pString18 != g_0000000141DEAF58)
            delete pString18;
        if (pString28 != g_0000000141DEAF58)
            delete pString28;
        if (pString30 != g_0000000141DEAF58)
            delete pString30;
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000140748C30
Message_140748C30* sub_0000000140748C30(Message_140748C30* pMessage, unsigned int nFlags)
{
    pMessage->~Message_140748C30();
    if (nFlags & 1)
    {
        GetAllocator_140748C30()->Free(pMessage);
    }
    return pMessage;
}
