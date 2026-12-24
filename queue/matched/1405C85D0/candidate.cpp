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

struct Vector_1405C9520;
void sub_00000001405C9520(Vector_1405C9520* pVector);   // 0x00000001405C9520
struct Vector_140174E10;
void sub_0000000140174E10(Vector_140174E10* pVector);   // 0x0000000140174E10

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_1405C85D0
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_1405C85D0()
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

struct DenseVector_1405C85D0
{
    void* aData[3];
    ~DenseVector_1405C85D0() { sub_00000001405C9520(reinterpret_cast<Vector_1405C9520*>(this)); }
};

struct SparseVector_1405C85D0
{
    void* aData[3];
    ~SparseVector_1405C85D0() { sub_0000000140174E10(reinterpret_cast<Vector_140174E10*>(this)); }
};

// An EnTT storage: its sparse pages, packed entities, then the component arrays.
struct Storage_1405C85D0
{
    void* pUnknown00;                       // 0x00
    SparseVector_1405C85D0 tSparse;              // 0x08
    PlainVector_1405C85D0 tPacked;               // 0x20
    DenseVector_1405C85D0 tDense;                // 0x38
    PlainVector_1405C85D0 tFirst;                // 0x50
    PlainVector_1405C85D0 tSecond;               // 0x68
    PlainVector_1405C85D0 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x00000001405C85D0
Storage_1405C85D0* sub_00000001405C85D0(Storage_1405C85D0* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_1405C85D0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

