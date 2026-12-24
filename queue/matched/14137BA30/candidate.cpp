// Destructor of a generated message: frees its own copy of the string field (not the shared empty string), deletes
// the sub-message unless this is the default instance, then frees the unknown-field text and restores the base.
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
    virtual void Slot1();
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
inline IAllocator* GetAllocator_000000014137BA30()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct ProtoString_14132B2C0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x10];                 // 0x18

    __forceinline ~ProtoString_14132B2C0()
    {
        if ((long long)nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct IMessage_000000014137BA30
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417120A0[];   // 0x00000001417120A0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Base_000000014137BA30
{
    const void* pVtbl;
    ~Base_000000014137BA30() { pVtbl = g_000000014167F0C8; }
};

struct IProvider : Base_000000014137BA30
{
    ProtoString_14132B2C0 tUnknownFields;    // 0x08
    char aUnk30[0x10];                              // 0x30
    ProtoString_14132B2C0* pText;            // 0x40
    IMessage_000000014137BA30* pChild;              // 0x48
    ~IProvider();
};

extern IProvider* g_0000000141D216E0;   // 0x0000000141D216E0
// iblis: differs the message's default instance, only compared by address here; typed as this message so the comparison needs no cast

inline IProvider::~IProvider()
{
    ProtoString_14132B2C0* pString = pText;
    if (pString == g_0000000141CFBD30)
    {
        pVtbl = g_00000001417120A0;
    }
    else
    {
        pVtbl = g_00000001417120A0;
        if (pString)
        {
            pString->~ProtoString_14132B2C0();
            GetAllocator_000000014137BA30()->Free(pString);
        }
    }
    if (this != g_0000000141D216E0 && pChild)
        pChild->DeletingDestructor(1);
}

// 0x000000014137BA30
void sub_000000014137BA30(IProvider* pThis)
{
    pThis->~IProvider();
}
