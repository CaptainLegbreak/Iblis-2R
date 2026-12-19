struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

extern const char g_000000014174B8E8[];   // 0x000000014174B8E8

struct Object_140728540
{
    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    void* p28;                      // 0x28
    int n30;                        // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40
    void* p48;                      // 0x48
    void* p50;                      // 0x50
};

inline Object_140728540* Construct_140728540(void* pMemory)
{
    Object_140728540* pObject = (Object_140728540*)pMemory;
    pObject->pVtbl = g_000000014174B8E8;
    pObject->p08 = 0;
    pObject->p20 = 0;
    pObject->p28 = 0;
    pObject->n30 = 0;
    pObject->p10 = 0;
    pObject->p18 = 0;
    pObject->p38 = 0;
    pObject->p40 = 0;
    pObject->p48 = 0;
    pObject->p50 = 0;
    return pObject;
}

// Allocates a new, empty object from the default allocator.
// 0x0000000140728540
Object_140728540* sub_0000000140728540()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_140728540), 16);
    return pMemory ? Construct_140728540(pMemory) : nullptr;
}
