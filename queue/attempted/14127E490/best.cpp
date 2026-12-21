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
inline IAllocator* GetAllocator_141182D40()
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

extern const char g_00000001417ECC38[];   // 0x00000001417ECC38

// A generated message with a message field (0x20) and a string field (0x28).
struct Message_14127E490 : Base_141182D40
{
    unsigned int nHasBits;              // 0x18
    char pad1C[4];
    IMessage_140747900* pMessage20;     // 0x20
    ProtoString_1413B9650* pString28;   // 0x28
};

extern void* g_0000000141E10310;   // 0x0000000141E10310

// The destructor, written out: deletes the string unless it is the shared empty one and, unless this is the
// default instance, the message field.
// 0x000000014127E490
void sub_000000014127E490(Message_14127E490* pMessage)
{
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pMessage->pVtbl = g_00000001417ECC38;
    if (pMessage->pString28 != pEmpty)
        delete pMessage->pString28;
    if (pMessage != g_0000000141E10310)
    {
        if (pMessage->pMessage20)
            pMessage->pMessage20->DeletingDestructor(1);
    }
    pMessage->Base_141182D40::~Base_141182D40();
}
