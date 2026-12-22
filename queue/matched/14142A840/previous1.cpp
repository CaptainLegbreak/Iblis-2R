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
inline IAllocator* GetAllocator_14142A840()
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
        GetAllocator_14142A840()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001418111D0[];   // 0x00000001418111D0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// The base message: its unknown-field text is freed unless the capacity is negative, then it leaves the base vtable.
struct Base_14142A840
{
    const void* pVtbl;                      // 0x00
    char* pUnknown;                         // 0x08
    long long nUnknownSize;                 // 0x10
    long long nUnknownCapacity;             // 0x18

    ~Base_14142A840()
    {
        if (nUnknownCapacity >= 0)
        {
            void* pMemory = pUnknown;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with two string fields.
struct Message_14142A840 : Base_14142A840
{
    char pad20[0x28];
    ProtoString_1413B9650* pString48;       // 0x48
    ProtoString_1413B9650* pString50;       // 0x50

    // Deletes each string that is not the shared empty one.
    ~Message_14142A840()
    {
        pVtbl = g_00000001418111D0;
        if (pString48 != g_0000000141DEAF58)
            delete pString48;
        if (pString50 != g_0000000141DEAF58)
            delete pString50;
    }
};

// The destructor.
// 0x000000014142A840
void sub_000000014142A840(Message_14142A840* pMessage)
{
    pMessage->~Message_14142A840();
}
