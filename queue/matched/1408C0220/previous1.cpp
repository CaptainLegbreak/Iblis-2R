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

struct Vector_1408C1640;
void sub_00000001408C1640(Vector_1408C1640* pVector);   // 0x00000001408C1640
struct Vector_1401B2760;
void sub_00000001401B2760(Vector_1401B2760* pVector);   // 0x00000001401B2760

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_1408C0220
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_1408C0220()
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

struct DenseVector_1408C0220
{
    void* aData[3];
    ~DenseVector_1408C0220() { sub_00000001408C1640(reinterpret_cast<Vector_1408C1640*>(this)); }
};

struct SparseVector_1408C0220
{
    void* aData[3];
    ~SparseVector_1408C0220() { sub_00000001401B2760(reinterpret_cast<Vector_1401B2760*>(this)); }
};

// An EnTT storage: its sparse pages, packed entities, then the component arrays.
struct Storage_1408C0220
{
    void* pUnknown00;                       // 0x00
    SparseVector_1408C0220 tSparse;              // 0x08
    PlainVector_1408C0220 tPacked;               // 0x20
    DenseVector_1408C0220 tDense;                // 0x38
    PlainVector_1408C0220 tFirst;                // 0x50
    PlainVector_1408C0220 tSecond;               // 0x68
    PlainVector_1408C0220 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x00000001408C0220
Storage_1408C0220* sub_00000001408C0220(Storage_1408C0220* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_1408C0220();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

