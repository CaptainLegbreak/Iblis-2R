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

extern void* g_0000000141802038[];   // 0x0000000141802038
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520


inline void FreeProtoString(ProtoString_1413B9650* pOld)
{
    if (pOld != g_0000000141DEAF58 && pOld)
    {
        pOld->~ProtoString_1413B9650();
        GetAllocator()->Free(pOld);
    }
}

// A packed repeated scalar field; its storage is freed unless the capacity is negative.
struct Packed_141416ED0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Packed_141416ED0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// The base message: its destructor leaves the base vtable.
struct Base_141416ED0
{
    const void* pVtbl;                      // 0x00

    ~Base_141416ED0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

struct Message_141416ED0 : Base_141416ED0
{
    Packed_141416ED0 tValues;               // 0x08
    char pad20[0x18];
    ProtoString_1413B9650* pFirst;          // 0x38
    char aRepeatedB[0x18];                   // 0x40
    char aRepeatedA[0x18];                   // 0x58
    ProtoString_1413B9650* pSecond;         // 0x70

    ~Message_141416ED0();
};

// Frees both strings unless shared, then the two repeated message fields and the packed values; the base vtable comes
// last.
// 0x0000000141416ED0
Message_141416ED0::~Message_141416ED0()
{
    pVtbl = (const void*)g_0000000141802038;
    FreeProtoString(pFirst);
    FreeProtoString(pSecond);
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(aRepeatedA));
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(aRepeatedB));
}
