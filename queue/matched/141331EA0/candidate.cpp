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

extern const char g_0000000141718998[];   // 0x0000000141718998

// A string with an inline buffer; the top bit of the capacity marks the inline storage.
struct String_141331EA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18
};


struct Object_141331EA0
{
    Object_141331EA0() : pVtbl(g_0000000141718998)
    {
        tName.pData = tName.szBuffer;
        tName.nSize = 0;
        tName.nCapacity = 0x800000000000000fULL;
        tName.pData[0] = 0;
        p38 = 0;
        p40 = 0;
        p50 = 0;
        p58 = 0;
        p30 = 0;
        n48 = 0;
        b4C = 0;
        n68 = 0;
        p60 = 0;
    }

    const void* pVtbl;                      // 0x00
    String_141331EA0 tName;                 // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    int n48;                                // 0x48
    bool b4C;                               // 0x4C
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    int n68;                                // 0x68
};
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

// Allocates the object from the default allocator and constructs it: an empty inline string and zeroed fields.
// 0x0000000141331EA0
Object_141331EA0* sub_0000000141331EA0()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return new (pAllocator->Alloc(sizeof(Object_141331EA0), 0x10)) Object_141331EA0();
}
