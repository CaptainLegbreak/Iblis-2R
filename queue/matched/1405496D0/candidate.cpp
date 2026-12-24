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

struct Object_1405497D0;
void sub_00000001405497D0(Object_1405497D0* pVector);   // 0x00000001405497D0

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_1405496D0
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_1405496D0()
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

struct BaseSet_1405496D0
{
    char aData[0x50];
    ~BaseSet_1405496D0() { sub_00000001405497D0(reinterpret_cast<Object_1405497D0*>(this)); }
};

// An EnTT storage: its sparse set base, then the component arrays.
struct Storage_1405496D0 : BaseSet_1405496D0
{
    PlainVector_1405496D0 tFirst;                // 0x50
    PlainVector_1405496D0 tSecond;               // 0x68
    PlainVector_1405496D0 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x00000001405496D0
Storage_1405496D0* sub_00000001405496D0(Storage_1405496D0* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_1405496D0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

