// Creates a new message object: a string field, four zeroed pointer fields and a zeroed int.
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

inline void* operator new(unsigned long long, void* p) { return p; }
extern const char g_000000014180BCF8[];   // 0x000000014180BCF8

struct String_14140D5F0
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

struct Message_14140D5F0
{
    const void* pVtbl;          // 0x00
    String_14140D5F0 tName;     // 0x08
    void* p30;                  // 0x30
    void* p38;                  // 0x38
    void* p40;                  // 0x40
    void* p48;                  // 0x48
    int n50;                    // 0x50

    Message_14140D5F0()
    {
        pVtbl = g_000000014180BCF8;
        tName.Init();
        p40 = nullptr;
        p48 = nullptr;
        n50 = 0;
        p30 = nullptr;
        p38 = nullptr;
    }
};

// 0x000000014140D5F0
Message_14140D5F0* sub_000000014140D5F0()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    return pMemory ? new (pMemory) Message_14140D5F0 : nullptr;
}
