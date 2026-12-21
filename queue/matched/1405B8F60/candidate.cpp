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

struct Object_1405B9060;
void sub_00000001405B9060(Object_1405B9060* pVector);   // 0x00000001405B9060

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_1405B8F60
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_1405B8F60()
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

struct BaseSet_1405B8F60
{
    char aData[0x50];
    ~BaseSet_1405B8F60() { sub_00000001405B9060(reinterpret_cast<Object_1405B9060*>(this)); }
};

// An EnTT storage: its sparse set base, then the component arrays.
struct Storage_1405B8F60 : BaseSet_1405B8F60
{
    PlainVector_1405B8F60 tFirst;                // 0x50
    PlainVector_1405B8F60 tSecond;               // 0x68
    PlainVector_1405B8F60 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x00000001405B8F60
Storage_1405B8F60* sub_00000001405B8F60(Storage_1405B8F60* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_1405B8F60();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

