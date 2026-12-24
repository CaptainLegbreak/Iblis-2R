struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// A buffer freed through the global allocator.
struct Buffer_1406238B0
{
    void* pData;
    ~Buffer_1406238B0()
    {
        if (pData)
            reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// A vector whose storage may be borrowed (the top bit of the capacity).
struct Vector_1406238B0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    ~Vector_1406238B0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1406238B0
{
    char ab0000[0x20];
    Buffer_1406238B0 tBuffer20;     // 0x20
    char ab0028[0x40 - 0x28];
    Buffer_1406238B0 tBuffer40;     // 0x40
    char ab0048[0x58 - 0x48];
    Vector_1406238B0 tVector58;     // 0x58
    char ab0070[0x80 - 0x70];
    Vector_1406238B0 tVector80;     // 0x80
    char ab0098[0xA8 - 0x98];
    Vector_1406238B0 tVectorA8;     // 0xA8

    Object_1406238B0* sub_00000001406238B0(unsigned int nFlags);
};

// The deleting destructor.
// 0x00000001406238B0
Object_1406238B0* Object_1406238B0::sub_00000001406238B0(unsigned int nFlags)
{
    this->~Object_1406238B0();
    if (nFlags & 1)
        GetAllocator()->Free(this);
    return this;
}
