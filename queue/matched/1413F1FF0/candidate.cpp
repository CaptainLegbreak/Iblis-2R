extern const char g_0000000141791380[];   // 0x0000000141791380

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

struct String_00000001413F1FF0
{
    String_00000001413F1FF0() : pData(aInline), nLength(0)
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

struct Object_00000001413F1FF0
{
    Object_00000001413F1FF0() : pVtbl(g_0000000141791380), p30(0), p38(0)
    {
    }

    const void* pVtbl;                              // 0x00
    String_00000001413F1FF0 tName;                              // 0x08
    void* p30;                                      // 0x30
    void* p38;                                      // 0x38
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// Allocates an object with an empty name from the default allocator.
// 0x00000001413F1FF0
Object_00000001413F1FF0* sub_00000001413F1FF0()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return new (pAllocator->Alloc(0x40, 0x10)) Object_00000001413F1FF0();
}
