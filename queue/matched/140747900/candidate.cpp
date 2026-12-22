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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_141182D40()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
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
        GetAllocator_141182D40()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417CBA20[];   // 0x00000001417CBA20
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_141182D40
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_141182D40()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct IMessage_140747900
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_000000014174F9E8[];   // 0x000000014174F9E8

// A generated message with 2 string fields and 2 message fields.
struct Message_140747900 : Base_141182D40
{
    ProtoString_1413B9650* pString18;   // 0x18
    ProtoString_1413B9650* pString20;   // 0x20
    IMessage_140747900* pMessage28;     // 0x28
    IMessage_140747900* pMessage30;     // 0x30
};

extern void* PlayerReport_default_instance_;   // 0x0000000141DDCE48

// The destructor, written out: deletes each string that is not the shared empty one and, unless this is the default
// instance, each message field.
// 0x0000000140747900
void sub_0000000140747900(Message_140747900* pMessage)
{
    pMessage->pVtbl = g_000000014174F9E8;
    if (pMessage->pString18 != g_0000000141DEAF58)
        delete pMessage->pString18;
    if (pMessage->pString20 != g_0000000141DEAF58)
        delete pMessage->pString20;
    if (pMessage != PlayerReport_default_instance_)
    {
        if (pMessage->pMessage28)
            pMessage->pMessage28->DeletingDestructor(1);
        if (pMessage->pMessage30)
            pMessage->pMessage30->DeletingDestructor(1);
    }
    pMessage->Base_141182D40::~Base_141182D40();
}
