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
inline IAllocator* GetAllocator_141151E20()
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
        GetAllocator_141151E20()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_00000001416E7D88[];   // 0x00000001416E7D88
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// The base message: its destructor leaves the base vtable.
struct Base_141151E20
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_141151E20()
    {
        sub_0000000140A02FE0(aMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// A repeated field, released by its own destructor.
struct Member30_141151E20
{
    char aData[0x18];
    ~Member30_141151E20() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
};

// A generated message with 2 string fields and a repeated field.
struct Message_141151E20 : Base_141151E20
{
    char pad18[0x8];
    ProtoString_14132B2C0* pString20;   // 0x20
    ProtoString_14132B2C0* pString28;   // 0x28
    Member30_141151E20 tMember30;       // 0x30

    // Deletes each string that is not the shared empty one.
    ~Message_141151E20()
    {
        pVtbl = g_00000001416E7D88;
        if (pString20 != g_0000000141CFBD30)
            delete pString20;
        if (pString28 != g_0000000141CFBD30)
            delete pString28;
    }
};

// The destructor.
// 0x0000000141151E20
void sub_0000000141151E20(Message_141151E20* pMessage)
{
    pMessage->~Message_141151E20();
}
