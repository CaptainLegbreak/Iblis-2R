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
inline IAllocator* GetAllocator_000000014140A850()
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

struct IMessage_000000014140A850
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417FF3B0[];   // 0x00000001417FF3B0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Base_000000014140A850
{
    const void* pVtbl;
    ~Base_000000014140A850() { pVtbl = g_000000014176C5F0; }
};

struct Message_000000014140A850 : Base_000000014140A850
{
    ProtoString_1413B9650 tUnknownFields;    // 0x08
    char aUnk30[0x10];                              // 0x30
    ProtoString_1413B9650* pText;            // 0x40
    IMessage_000000014140A850* pChild;              // 0x48
    ~Message_000000014140A850();
};

extern Message_000000014140A850* g_0000000141E108E8;   // 0x0000000141E108E8
// iblis: differs the message's default instance, only compared by address here; typed as this message so the comparison needs no cast

inline Message_000000014140A850::~Message_000000014140A850()
{
    ProtoString_1413B9650* pString = pText;
    if (pString == g_0000000141DEAF58)
    {
        pVtbl = g_00000001417FF3B0;
    }
    else
    {
        pVtbl = g_00000001417FF3B0;
        if (pString)
        {
            pString->~ProtoString_1413B9650();
            GetAllocator_000000014140A850()->Free(pString);
        }
    }
    if (this != g_0000000141E108E8 && pChild)
        pChild->DeletingDestructor(1);
}

// 0x000000014140A850
void sub_000000014140A850(Message_000000014140A850* pThis)
{
    pThis->~Message_000000014140A850();
}
