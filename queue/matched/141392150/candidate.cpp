// Ported by tools/clone_port.py from the verified 0x0000000141397950 (sub_0000000141397950): the same code once relocations are masked.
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
inline IAllocator* GetAllocator_141397950()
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
        GetAllocator_141397950()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_000000014171D278[];   // 0x000000014171D278
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// The base message: its destructor leaves the base vtable.
struct Base_141397950
{
    const void* pVtbl;   // 0x00
    ~Base_141397950()
    {
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message with 2 string field(s) and its unknown-field data at +8.
struct Message_141397950 : Base_141397950
{
    ProtoString_14132B2C0 tMetadata;   // 0x08
    char aFields20[0x18];   // 0x20
    ProtoString_14132B2C0* pString38;   // 0x38
    ProtoString_14132B2C0* pString40;   // 0x40

    // Deletes each string that is not the shared empty one.
};

// The complete destructor, written out: the submessages, then the members and the base.
// 0x0000000141392150
void sub_0000000141392150(Message_141397950* pMessage)
{
    pMessage->pVtbl = g_000000014171D278;
    if (pMessage->pString38 != g_0000000141CFBD30)
        delete pMessage->pString38;
    if (pMessage->pString40 != g_0000000141CFBD30)
        delete pMessage->pString40;
    pMessage->tMetadata.~ProtoString_14132B2C0();
    pMessage->Base_141397950::~Base_141397950();
}
