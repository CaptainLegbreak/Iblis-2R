struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1405D3E90
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1405D3E90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The same buffer, cleared after the free.
struct ResetBuffer_1405D3E90
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~ResetBuffer_1405D3E90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_1405D3E90
{
    char unk0x00[0x08];
    Buffer_1405D3E90 tName;                 // 0x08
    char unk0x20[0xF0 - 0x20];
    ResetBuffer_1405D3E90 tData;            // 0xF0
};

// Scalar deleting destructor: frees both buffers, then the object through the default allocator when bit 0 is set.
// 0x00000001405D3E90
Object_1405D3E90* sub_00000001405D3E90(Object_1405D3E90* pObject, unsigned int nFlags)
{
    pObject->~Object_1405D3E90();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
