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
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_0000000141820CA0[];   // 0x0000000141820CA0

// A string with an inline buffer; the top bit of the capacity marks the inline storage.
struct String_14151C260
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18
};


struct Object_14151C260
{
    Object_14151C260() : pVtbl(g_0000000141820CA0)
    {
        tName.pData = tName.szBuffer;
        tName.nSize = 0;
        tName.nCapacity = 0x800000000000000fULL;
        tName.pData[0] = 0;
        p38 = 0;
        p40 = 0;
        n48 = 0;
        p58 = 0;
        p60 = 0;
        n68 = 0;
        p30 = 0;
        p50 = 0;
        n70 = 0;
    }

    const void* pVtbl;                      // 0x00
    String_14151C260 tName;                 // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    int n48;                                // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    int n68;                                // 0x68
    int n6C;                                // 0x6C
    int n70;                                // 0x70
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// Allocates the object from the default allocator and constructs it: an empty inline string and zeroed fields.
// 0x000000014151C260
Object_14151C260* sub_000000014151C260()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return new (pAllocator->Alloc(sizeof(Object_14151C260), 0x10)) Object_14151C260();
}
