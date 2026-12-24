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

extern void* g_00000001416EECB8[];   // 0x00000001416EECB8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Owned_14117AD70
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_000000014117A5F0;
// The message's default instance.
extern Deletable_000000014117A5F0* WhisperNotification_default_instance_;   // 0x0000000141D20C00

struct Message_14117AD70
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[8];
    Owned_14117AD70* pFirst;                // 0x18
    Owned_14117AD70* pSecond;               // 0x20
    ProtoString_14132B2C0* pText;           // 0x28

    ~Message_14117AD70();
};

// Frees the text unless it is the shared empty string, deletes both submessages unless this is the default instance,
// then the metadata member; the base vtable comes last.
// 0x000000014117AD70
Message_14117AD70::~Message_14117AD70()
{
    // non-original: the class's vtable store, written once per branch so it lands after the shared-string compare
    ProtoString_14132B2C0* pOld = pText;
    if (pOld != g_0000000141CFBD30)
    {
        pVtbl = (const void*)g_00000001416EECB8;
        if (pOld)
        {
            pOld->~ProtoString_14132B2C0();
            GetAllocator()->Free(pOld);
        }
    }
    else
        pVtbl = (const void*)g_00000001416EECB8;
    if ((void*)this != (void*)WhisperNotification_default_instance_)
    {
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
    sub_0000000140A02FE0(&pMetadata);
    pVtbl = g_000000014167F0C8;
}
