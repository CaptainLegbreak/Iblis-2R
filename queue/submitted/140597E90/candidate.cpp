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

struct Object_140597F90;
void sub_0000000140597F90(Object_140597F90* pVector);   // 0x0000000140597F90

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_140597E90
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_140597E90()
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

struct BaseSet_140597E90
{
    char aData[0x50];
    ~BaseSet_140597E90() { sub_0000000140597F90(reinterpret_cast<Object_140597F90*>(this)); }
};

// An EnTT storage: its sparse set base, then the component arrays.
struct Storage_140597E90 : BaseSet_140597E90
{
    PlainVector_140597E90 tFirst;                // 0x50
    PlainVector_140597E90 tSecond;               // 0x68
    PlainVector_140597E90 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x0000000140597E90
Storage_140597E90* sub_0000000140597E90(Storage_140597E90* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_140597E90();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

