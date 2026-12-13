inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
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
extern const char g_00000001417D2968[];   // 0x00000001417D2968

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct List_1411C3730
{
    void* pHead;                            // 0x00
    void* pTail;                            // 0x08
    int nCount;                             // 0x10

    List_1411C3730() : pHead(0), pTail(0), nCount(0) {}
};

struct Object_1411C3730
{
    const void* pVtbl;                      // 0x00
    void* pOwner;                           // 0x08
    void* pData;                            // 0x10
    List_1411C3730 tFirst;                  // 0x18
    List_1411C3730 tSecond;                 // 0x30

    Object_1411C3730() : pOwner(0)
    {
        pVtbl = g_00000001417D2968;
        pData = 0;
    }
};

// Allocates a 0x48-byte object through the default allocator and constructs it, or returns null when the allocation fails.
// 0x00000001411C3730
Object_1411C3730* sub_00000001411C3730()
{
    void* pMemory = GetAllocator()->Alloc(0x48, 16);
    if (pMemory)
        return new (pMemory) Object_1411C3730;
    return 0;
}
