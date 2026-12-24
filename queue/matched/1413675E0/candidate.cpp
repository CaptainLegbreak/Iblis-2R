// Ported by tools/clone_port.py from the verified 0x0000000141388B10 (Message_1413675E0::~Message_1413675E0): the same code once relocations are masked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// A heap string; its characters are freed only when the capacity is not negative.
struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// The shared empty string.
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

extern char g_000000014171CDB8[];   // 0x000000014171CDB8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

// An inline-buffer string member.
struct SmallString_141388B10
{
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18, negative: inline storage
    char aInline[16];                       // 0x20

    ~SmallString_141388B10()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// A repeated field with an out-of-line destructor.
struct Repeated_141388B10
{
    unsigned long long nFirst;

    ~Repeated_141388B10()
    {
        sub_00000001406B4820((Array_1406B4820*)this);
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_141388B10
{
    const void* pVtbl;                      // 0x00

    ~Base_141388B10()
    {
        pVtbl = g_000000014167F0C8;
    }
};

struct Message_1413675E0 : Base_141388B10
{
    SmallString_141388B10 tName;            // 0x08
    char pad30[8];
    Repeated_141388B10 tItems;              // 0x38
    char pad40[0x10];
    ProtoString_14132B2C0* pText;           // 0x50

    ~Message_1413675E0();
};

// Frees the text unless it is the shared empty string; the members and the base follow.
// 0x00000001413675E0
Message_1413675E0::~Message_1413675E0()
{
    // non-original: the class's vtable store, written once per branch so it lands after the shared-string compare
    ProtoString_14132B2C0* pOld = pText;
    if (pOld != g_0000000141CFBD30)
    {
        pVtbl = g_000000014171CDB8;
        if (pOld)
        {
            pOld->~ProtoString_14132B2C0();
            GetAllocator()->Free(pOld);
        }
    }
    else
        pVtbl = g_000000014171CDB8;
}
