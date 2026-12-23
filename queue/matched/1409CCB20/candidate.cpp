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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_0000000140A15F10(void* a1, int a2, void* a3);   // 0x0000000140A15F10
// iblis: differs called with the registry's address only, as 0x14098C480 does
struct Registry_140A15F10;
extern Registry_140A15F10 g_0000000141D0C9E8;   // 0x0000000141D0C9E8

// A buffer handed back to the registry (kind 0x1B) when destroyed.
struct Buffer_1409CCB20
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    ~Buffer_1409CCB20()
    {
        if (pData)
            sub_0000000140A15F10(&g_0000000141D0C9E8, 0x1B, pData);
    }
};

struct Object_1409CCB20
{
    char aPad00[0x28];
    Buffer_1409CCB20 tFirst;                // 0x28
    Buffer_1409CCB20 tSecond;               // 0x40
    Buffer_1409CCB20 tThird;                // 0x58
    Buffer_1409CCB20 tFourth;               // 0x70
};

struct Deleter_1409CCB20
{
    void operator()(Object_1409CCB20* pObject) const;
};

// Deleter: destroys the object (its four buffers, last first) and frees it through the global allocator.
// 0x00000001409CCB20
void Deleter_1409CCB20::operator()(Object_1409CCB20* pObject) const
{
    if (pObject)
    {
        pObject->~Object_1409CCB20();
        GetAllocator()->Free(pObject);
    }
}
