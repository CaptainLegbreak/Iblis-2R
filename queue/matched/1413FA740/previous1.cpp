// Ported by tools/clone_port.py from the verified 0x0000000141426780 (sub_0000000141426780): the same code once relocations are masked.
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
inline IAllocator* GetAllocator_141426780()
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
        GetAllocator_141426780()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014180A418[];   // 0x000000014180A418
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// The base message: its destructor leaves the base vtable.
struct Base_141426780
{
    const void* pVtbl;   // 0x00
    ~Base_141426780()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message with 2 string field(s) and its unknown-field data at +8.
struct Message_141426780 : Base_141426780
{
    ProtoString_1413B9650 tMetadata;   // 0x08
    char aFields20[0x18];   // 0x20
    ProtoString_1413B9650* pString38;   // 0x38
    ProtoString_1413B9650* pString40;   // 0x40

    // Deletes each string that is not the shared empty one.
};

// The complete destructor, written out: the submessages, then the members and the base.
// 0x00000001413FA740
void sub_00000001413FA740(Message_141426780* pMessage)
{
    pMessage->pVtbl = g_000000014180A418;
    if (pMessage->pString38 != g_0000000141DEAF58)
        delete pMessage->pString38;
    if (pMessage->pString40 != g_0000000141DEAF58)
        delete pMessage->pString40;
    pMessage->tMetadata.~ProtoString_1413B9650();
    pMessage->Base_141426780::~Base_141426780();
}
