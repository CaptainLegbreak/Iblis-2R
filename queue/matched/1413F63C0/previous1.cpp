// Ported by tools/clone_port.py from the verified 0x0000000141417930 (Message_1413F63C0::~Message_1413F63C0): the same code once relocations are masked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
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
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// A heap string; its characters are freed only when the capacity is not negative.
struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
// The shared empty string.
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

extern const char g_0000000141809BE8[];   // 0x0000000141809BE8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

// An inline-buffer string member.
struct SmallString_141417930
{
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18, negative: inline storage
    char aInline[16];                       // 0x20

    ~SmallString_141417930()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// A repeated field with an out-of-line destructor.
struct Repeated_141417930
{
    unsigned long long nFirst;

    ~Repeated_141417930()
    {
        sub_0000000140724520((Array_140724520*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_141417930
{
    const void* pVtbl;                      // 0x00

    ~Base_141417930()
    {
        pVtbl = g_000000014176C5F0;
    }
};

struct Message_1413F63C0 : Base_141417930
{
    SmallString_141417930 tName;            // 0x08
    char pad30[8];
    Repeated_141417930 tItems;              // 0x38
    char pad40[0x10];
    ProtoString_1413B9650* pText;           // 0x50

    ~Message_1413F63C0();
};

// Frees the text unless it is the shared empty string; the members and the base follow.
// 0x00000001413F63C0
Message_1413F63C0::~Message_1413F63C0()
{
    // non-original: the class's vtable store, written once per branch so it lands after the shared-string compare
    ProtoString_1413B9650* pOld = pText;
    if (pOld != g_0000000141DEAF58)
    {
        pVtbl = g_0000000141809BE8;
        if (pOld)
        {
            pOld->~ProtoString_1413B9650();
            GetAllocator()->Free(pOld);
        }
    }
    else
        pVtbl = g_0000000141809BE8;
}
