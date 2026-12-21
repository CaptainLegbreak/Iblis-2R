struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_1405987D0;
void sub_00000001405987D0(Object_1405987D0* pVector);   // 0x00000001405987D0

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_1405986D0
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_1405986D0()
    {
        void* pStorage = pBegin;
        if (pStorage)
        {
            sub_00000001406DC3E0()->Free(pStorage);
            pBegin = nullptr;
            pEnd = nullptr;
            pCapacity = nullptr;
        }
    }
};

struct BaseSet_1405986D0
{
    char aData[0x50];
    ~BaseSet_1405986D0() { sub_00000001405987D0(reinterpret_cast<Object_1405987D0*>(this)); }
};

// An EnTT storage: its sparse set base, then the component arrays.
struct Storage_1405986D0 : BaseSet_1405986D0
{
    PlainVector_1405986D0 tFirst;                // 0x50
    PlainVector_1405986D0 tSecond;               // 0x68
    PlainVector_1405986D0 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x00000001405986D0
Storage_1405986D0* sub_00000001405986D0(Storage_1405986D0* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_1405986D0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

