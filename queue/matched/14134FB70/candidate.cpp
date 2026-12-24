extern const char g_000000014171A268[];   // 0x000000014171A268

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

struct String_000000014134FB70
{
    String_000000014134FB70() : pData(aInline), nLength(0)
    {
        nCapacity = 15;
        bInline = 1;
        *pData = 0;
    }

    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18
};

struct Object_000000014134FB70
{
    Object_000000014134FB70() : pVtbl(g_000000014171A268), p30(0), p38(0)
    {
    }

    const void* pVtbl;                              // 0x00
    String_000000014134FB70 tName;                              // 0x08
    void* p30;                                      // 0x30
    void* p38;                                      // 0x38
};
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

// Allocates an object with an empty name from the default allocator.
// 0x000000014134FB70
Object_000000014134FB70* sub_000000014134FB70()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return new (pAllocator->Alloc(0x40, 0x10)) Object_000000014134FB70();
}
