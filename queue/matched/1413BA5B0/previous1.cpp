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

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_0000000141805248[];   // 0x0000000141805248

struct String_1413BA5B0
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10 (top bit marks the inline buffer)
    char aInline[0x10];           // 0x18

    String_1413BA5B0() : pData(aInline), nSize(0), nCapacity(0x800000000000000FULL)
    {
        pData[0] = 0;
    }
};

struct Entry_1413BA5B0
{
    const void* pVtbl;            // 0x00
    String_1413BA5B0 tName;       // 0x08
    void* p30;                    // 0x30
    void* p38;                    // 0x38
    int n40;                      // 0x40

    Entry_1413BA5B0() : pVtbl(g_0000000141805248), p30(0), p38(0), n40(0) {}
};

// 0x00000001413BA5B0
Entry_1413BA5B0* sub_00000001413BA5B0()
{
    void* pMemory = GetAllocator()->Alloc(0x48, 0x10);
    return pMemory ? new (pMemory) Entry_1413BA5B0() : 0;
}
