// Creates an empty named entry on the default heap; null when the allocation fails.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_0000000141718280[];   // 0x0000000141718280

struct String_14132C220
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10 (top bit marks the inline buffer)
    char aInline[0x10];           // 0x18

    String_14132C220() : pData(aInline), nSize(0), nCapacity(0x800000000000000FULL)
    {
        pData[0] = 0;
    }
};

struct Entry_14132C220
{
    const void* pVtbl;            // 0x00
    String_14132C220 tName;       // 0x08
    void* p30;                    // 0x30
    void* p38;                    // 0x38
    int n40;                      // 0x40

    Entry_14132C220() : pVtbl(g_0000000141718280), p30(0), p38(0), n40(0) {}
};

// 0x000000014132C220
Entry_14132C220* sub_000000014132C220()
{
    void* pMemory = GetAllocator()->Alloc(0x48, 0x10);
    return pMemory ? new (pMemory) Entry_14132C220() : 0;
}
