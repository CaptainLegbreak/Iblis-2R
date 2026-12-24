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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_00000001409A3300(void* a1, int a2, void* a3);   // 0x00000001409A3300
// iblis: differs called with the registry's address only, as 0x1409198E0 does
struct Registry_1409A3300;
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818

// A buffer handed back to the registry (kind 0x1B) when destroyed.
struct Buffer_140959F10
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    ~Buffer_140959F10()
    {
        if (pData)
            sub_00000001409A3300(&g_0000000141C1D818, 0x1B, pData);
    }
};

struct Object_140959F10
{
    char aPad00[0x28];
    Buffer_140959F10 tFirst;                // 0x28
    Buffer_140959F10 tSecond;               // 0x40
    Buffer_140959F10 tThird;                // 0x58
    Buffer_140959F10 tFourth;               // 0x70
};

struct Deleter_140959F10
{
    void operator()(Object_140959F10* pObject) const;
};

// Deleter: destroys the object (its four buffers, last first) and frees it through the global allocator.
// 0x0000000140959F10
void Deleter_140959F10::operator()(Object_140959F10* pObject) const
{
    if (pObject)
    {
        pObject->~Object_140959F10();
        GetAllocator()->Free(pObject);
    }
}
