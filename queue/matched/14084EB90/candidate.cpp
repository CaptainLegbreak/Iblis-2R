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

struct Object_14084EC90;
void sub_000000014084EC90(Object_14084EC90* pVector);   // 0x000000014084EC90

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_14084EB90
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_14084EB90()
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

struct BaseSet_14084EB90
{
    char aData[0x50];
    ~BaseSet_14084EB90() { sub_000000014084EC90(reinterpret_cast<Object_14084EC90*>(this)); }
};

// An EnTT storage: its sparse set base, then the component arrays.
struct Storage_14084EB90 : BaseSet_14084EB90
{
    PlainVector_14084EB90 tFirst;                // 0x50
    PlainVector_14084EB90 tSecond;               // 0x68
    PlainVector_14084EB90 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x000000014084EB90
Storage_14084EB90* sub_000000014084EB90(Storage_14084EB90* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_14084EB90();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

