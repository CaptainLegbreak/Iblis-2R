// Creates a new message object: a string field, three zeroed numeric fields and two zeroed pointers.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline void* operator new(unsigned long long, void* p) { return p; }
extern const char g_00000001417182E0[];   // 0x00000001417182E0

struct String_14132D970
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[0x10];

    void Init()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Message_14132D970
{
    const void* pVtbl;          // 0x00
    String_14132D970 tName;     // 0x08
    void* p30;                  // 0x30
    void* p38;                  // 0x38
    void* p40;                  // 0x40
    int n48;                    // 0x48
    void* p50;                  // 0x50

    Message_14132D970()
    {
        pVtbl = g_00000001417182E0;
        tName.Init();
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        p30 = nullptr;
        p50 = nullptr;
    }
};

// 0x000000014132D970
Message_14132D970* sub_000000014132D970()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    return pMemory ? new (pMemory) Message_14132D970 : nullptr;
}
