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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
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

extern void* g_00000001417DC188[];   // 0x00000001417DC188
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Owned_1411FF5B0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Deletable_00000001411FEE30;
// The message's default instance.
extern Deletable_00000001411FEE30* WhisperNotification_default_instance_;   // 0x0000000141E0FE10

struct Message_1411FF5B0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[8];
    Owned_1411FF5B0* pFirst;                // 0x18
    Owned_1411FF5B0* pSecond;               // 0x20
    ProtoString_1413B9650* pText;           // 0x28

    ~Message_1411FF5B0();
};

// Frees the text unless it is the shared empty string, deletes both submessages unless this is the default instance,
// then the metadata member; the base vtable comes last.
// 0x00000001411FF5B0
Message_1411FF5B0::~Message_1411FF5B0()
{
    // non-original: the class's vtable store, written once per branch so it lands after the shared-string compare
    ProtoString_1413B9650* pOld = pText;
    if (pOld != g_0000000141DEAF58)
    {
        pVtbl = (const void*)g_00000001417DC188;
        if (pOld)
        {
            pOld->~ProtoString_1413B9650();
            GetAllocator()->Free(pOld);
        }
    }
    else
        pVtbl = (const void*)g_00000001417DC188;
    if ((void*)this != (void*)WhisperNotification_default_instance_)
    {
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
    sub_0000000140A7CCF0(&pMetadata);
    pVtbl = g_000000014176C5F0;
}
