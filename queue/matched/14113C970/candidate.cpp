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
inline IAllocator* GetAllocator_1410FE820()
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
        GetAllocator_1410FE820()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_00000001416E4D08[];   // 0x00000001416E4D08
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// The base message: its destructor leaves the base vtable.
struct Base_1410FE820
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1410FE820()
    {
        sub_0000000140A02FE0(aMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

// A nested message, deleted through its virtual destructor.
struct Child_14113C970
{
    virtual ~Child_14113C970();
};

// A generated message with one message field and one string field.
struct Message_14113CFA0 : Base_1410FE820
{
    Child_14113C970* pChild;   // 0x18
    ProtoString_14132B2C0* pString20;   // 0x20

    ~Message_14113CFA0();
};

// points at the default instance, which does not own its child
extern Message_14113CFA0* g_0000000141D20918;   // 0x0000000141D20918
// iblis: differs other units type this as a pointer to their own generated message; here it points at this message type

// Deletes the string unless it is the shared empty one, and the child unless this is the default instance.
// 0x000000014113C970
Message_14113CFA0::~Message_14113CFA0()
{
    // non-original: the class's vtable store, written once per branch so it stays after the first string check
    if (pString20 != g_0000000141CFBD30)
    {
        pVtbl = g_00000001416E4D08;
        delete pString20;
    }
    else
        pVtbl = g_00000001416E4D08;
    if (this != g_0000000141D20918)
        delete pChild;
}
