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
extern const char g_00000001418052A8[];   // 0x00000001418052A8

struct String_1413BBD00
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

struct Message_1413BBD00
{
    const void* pVtbl;          // 0x00
    String_1413BBD00 tName;     // 0x08
    void* p30;                  // 0x30
    void* p38;                  // 0x38
    void* p40;                  // 0x40
    int n48;                    // 0x48
    void* p50;                  // 0x50

    Message_1413BBD00()
    {
        pVtbl = g_00000001418052A8;
        tName.Init();
        p38 = nullptr;
        p40 = nullptr;
        n48 = 0;
        p30 = nullptr;
        p50 = nullptr;
    }
};

// 0x00000001413BBD00
Message_1413BBD00* sub_00000001413BBD00()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    return pMemory ? new (pMemory) Message_1413BBD00 : nullptr;
}
