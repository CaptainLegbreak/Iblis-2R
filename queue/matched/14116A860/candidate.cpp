// Ported by tools/clone_port.py from the verified 0x0000000141143560 (sub_0000000141143560): the same code once relocations are masked.
// Destructor of a generated message: frees its own copy of the string field (not the shared empty string), deletes
// the sub-message unless this is the default instance, destroys the unknown fields and restores the base vtable.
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
inline IAllocator* GetAllocator_0000000141143560()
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

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct IMessage_0000000141143560
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001416ECA58[];   // 0x00000001416ECA58
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Base_0000000141143560
{
    const void* pVtbl;
    ~Base_0000000141143560() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_0000000141143560
{
    void* pData;                        // 0x08
    ~Metadata_0000000141143560() { sub_0000000140A02FE0(this); }
};

struct Message : Base_0000000141143560
{
    Metadata_0000000141143560 tMetadata;            // 0x08
    char aUnk10[0x08];                              // 0x10
    ProtoString_14132B2C0* pText;                   // 0x18
    IMessage_0000000141143560* pChild;              // 0x20
    ~Message();
};

extern Message* g_0000000141D20AB8;   // 0x0000000141D20AB8
// iblis: differs the message's default instance, only compared by address here; typed as this message so the comparison needs no cast

inline Message::~Message()
{
    ProtoString_14132B2C0* pString = pText;
    if (pString == g_0000000141CFBD30)
    {
        pVtbl = g_00000001416ECA58;
    }
    else
    {
        pVtbl = g_00000001416ECA58;
        if (pString)
        {
            pString->~ProtoString_14132B2C0();
            GetAllocator_0000000141143560()->Free(pString);
        }
    }
    if (this != g_0000000141D20AB8 && pChild)
        pChild->DeletingDestructor(1);
}

// 0x000000014116A860
void sub_000000014116A860(Message* pThis)
{
    pThis->~Message();
}
