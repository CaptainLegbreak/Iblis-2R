struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_14054A590;
void sub_000000014054A590(Object_14054A590* pVector);   // 0x000000014054A590

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_14054A490
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_14054A490()
    {
        void* pStorage = pBegin;
        if (pStorage)
        {
            sub_000000014066C7B0()->Free(pStorage);
            pBegin = nullptr;
            pEnd = nullptr;
            pCapacity = nullptr;
        }
    }
};

struct BaseSet_14054A490
{
    char aData[0x50];
    ~BaseSet_14054A490() { sub_000000014054A590(reinterpret_cast<Object_14054A590*>(this)); }
};

// An EnTT storage: its sparse set base, then the component arrays.
struct Storage_14054A490 : BaseSet_14054A490
{
    PlainVector_14054A490 tFirst;                // 0x50
    PlainVector_14054A490 tSecond;               // 0x68
    PlainVector_14054A490 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x000000014054A490
Storage_14054A490* sub_000000014054A490(Storage_14054A490* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_14054A490();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

