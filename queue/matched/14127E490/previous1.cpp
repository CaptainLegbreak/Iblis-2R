// Ported by tools/clone_port.py from the verified 0x00000001411C7CC0 (sub_00000001411C7CC0): the same code once relocations are masked.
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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_00000001411C7CC0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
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

struct IMessage_00000001411C7CC0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417ECC38[];   // 0x00000001417ECC38
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Base_00000001411C7CC0
{
    const void* pVtbl;
    ~Base_00000001411C7CC0() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_00000001411C7CC0
{
    void* pData;                        // 0x08
    ~Metadata_00000001411C7CC0() { sub_0000000140A7CCF0(this); }
};

struct Message : Base_00000001411C7CC0
{
    Metadata_00000001411C7CC0 tMetadata;            // 0x08
    char aUnk10[0x08];                              // 0x10
    char pad18[8];
    IMessage_00000001411C7CC0* pChild;               // 0x20
    ProtoString_1413B9650* pText;                     // 0x28
    ~Message();
};

extern Message* default_instance_;   // 0x0000000141E10310
// iblis: differs the message's default instance, only compared by address here; typed as this message so the comparison needs no cast

inline Message::~Message()
{
    ProtoString_1413B9650* pString = pText;
    if (pString == g_0000000141DEAF58)
    {
        pVtbl = g_00000001417ECC38;
    }
    else
    {
        pVtbl = g_00000001417ECC38;
        if (pString)
        {
            pString->~ProtoString_1413B9650();
            GetAllocator_00000001411C7CC0()->Free(pString);
        }
    }
    if (this != default_instance_ && pChild)
        pChild->DeletingDestructor(1);
}

// 0x000000014127E490
void sub_000000014127E490(Message* pThis)
{
    pThis->~Message();
}
