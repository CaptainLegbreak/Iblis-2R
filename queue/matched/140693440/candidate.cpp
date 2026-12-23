struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// A buffer freed through the global allocator.
struct Buffer_140693440
{
    void* pData;
    ~Buffer_140693440()
    {
        if (pData)
            reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// A vector whose storage may be borrowed (the top bit of the capacity).
struct Vector_140693440
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    ~Vector_140693440()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_140693440
{
    char ab0000[0x20];
    Buffer_140693440 tBuffer20;     // 0x20
    char ab0028[0x40 - 0x28];
    Buffer_140693440 tBuffer40;     // 0x40
    char ab0048[0x58 - 0x48];
    Vector_140693440 tVector58;     // 0x58
    char ab0070[0x80 - 0x70];
    Vector_140693440 tVector80;     // 0x80
    char ab0098[0xA8 - 0x98];
    Vector_140693440 tVectorA8;     // 0xA8

    Object_140693440* sub_0000000140693440(unsigned int nFlags);
};

// The deleting destructor.
// 0x0000000140693440
Object_140693440* Object_140693440::sub_0000000140693440(unsigned int nFlags)
{
    this->~Object_140693440();
    if (nFlags & 1)
        GetAllocator()->Free(this);
    return this;
}
