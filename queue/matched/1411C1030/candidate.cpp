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
extern const char g_00000001417D1D88[];   // 0x00000001417D1D88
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

// A nested message, deleted through its virtual destructor.
struct Child_1411C1030
{
    virtual ~Child_1411C1030();
};

// A generated message with one message field and one string field.
struct Message_1411C1030 : Base_141182D40
{
    Child_1411C1030* pChild;   // 0x18
    ProtoString_1413B9650* pString20;   // 0x20

    ~Message_1411C1030();
};

// points at the default instance, which does not own its child
extern Message_1411C1030* g_0000000141E0FB10;   // 0x0000000141E0FB10
// iblis: differs other units type this as a pointer to their own generated message; here it points at this message type

// Deletes the string unless it is the shared empty one, and the child unless this is the default instance.
// 0x00000001411C1030
Message_1411C1030::~Message_1411C1030()
{
    // non-original: the class's vtable store, written once per branch so it stays after the first string check
    if (pString20 != g_0000000141DEAF58)
    {
        pVtbl = g_00000001417D1D88;
        delete pString20;
    }
    else
        pVtbl = g_00000001417D1D88;
    if (this != g_0000000141E0FB10)
        delete pChild;
}
