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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_00000001411B9AC0()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct ProtoString_1413B9650
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x10];                 // 0x18

    __forceinline ~ProtoString_1413B9650()
    {
        if ((long long)nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct IMessage_00000001411B9AC0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern void* g_00000001417D1C58[];   // 0x00000001417D1C58
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Base_00000001411B9AC0
{
    const void* pVtbl;
    ~Base_00000001411B9AC0() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_00000001411B9AC0
{
    void* pData;                        // 0x08
    ~Metadata_00000001411B9AC0() { sub_0000000140A7CCF0(this); }
};

struct Message : Base_00000001411B9AC0
{
    Metadata_00000001411B9AC0 tMetadata;            // 0x08
    char aUnk10[0x08];                              // 0x10
    IMessage_00000001411B9AC0* pChild;              // 0x18
    ProtoString_1413B9650* pText;                   // 0x20
    ~Message();
};

extern Message* DestroySessionRequest_default_instance_;   // 0x0000000141E0FAE8

inline Message::~Message()
{
    ProtoString_1413B9650* pString = pText;
    if (pString == g_0000000141DEAF58)
    {
        pVtbl = g_00000001417D1C58;
    }
    else
    {
        pVtbl = g_00000001417D1C58;
        if (pString)
        {
            pString->~ProtoString_1413B9650();
            GetAllocator_00000001411B9AC0()->Free(pString);
        }
    }
    if (this != DestroySessionRequest_default_instance_ && pChild)
        pChild->DeletingDestructor(1);
}

// 0x00000001411B9AC0
void sub_00000001411B9AC0(Message* pThis)
{
    pThis->~Message();
}
