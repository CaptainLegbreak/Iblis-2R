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

extern const char g_00000001416E1330[];   // 0x00000001416E1330
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Owned_14111AF20
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_14111AF20;
// The message's default instance.
extern Message_14111AF20* g_0000000141D207F8;   // 0x0000000141D207F8
// iblis: differs this unit's view of the message type; the other unit names it Message

inline void FreeProtoString(ProtoString_14132B2C0* pOld)
{
    if (pOld != g_0000000141CFBD30 && pOld)
    {
        pOld->~ProtoString_14132B2C0();
        GetAllocator()->Free(pOld);
    }
}

struct Message_14111AF20
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[8];
    Owned_14111AF20* pSub;                  // 0x18
    ProtoString_14132B2C0* pFirst;          // 0x20
    ProtoString_14132B2C0* pSecond;         // 0x28
    void* pBuffer;                          // 0x30
    char pad38[0x10];
    Array_1406B4820* pRepeatedDummy;        // 0x48 (address only)

    ~Message_14111AF20();
};

// Frees both strings unless shared, deletes the submessage unless this is the default instance, then the repeated
// field, the buffer and the metadata member; the base vtable comes last.
// 0x000000014111AF20
Message_14111AF20::~Message_14111AF20()
{
    pVtbl = (const void*)g_00000001416E1330;
    FreeProtoString(pFirst);
    FreeProtoString(pSecond);
    if (this != g_0000000141D207F8)
    {
        if (pSub)
            pSub->DeletingDestructor(1);
    }
    sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(&pRepeatedDummy));
    void* pOld = pBuffer;
    IAllocator* pAllocator = GetAllocator();
    if (pOld)
        pAllocator->Free(pOld);
    sub_0000000140A02FE0(&pMetadata);
    pVtbl = g_000000014167F0C8;
}
