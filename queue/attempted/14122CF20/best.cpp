// Allocates a generated message's 0x18-byte object through the default allocator and constructs it.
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
extern const char g_00000001417E22B8[];   // 0x00000001417E2188

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct CachedSize
{
    int nSize;
    CachedSize() : nSize(0) {}
};

struct Object_14122CF20
{
    const void* pVtbl;
    void* p8;
    int nHasBits;
    int nCachedSize;

    Object_14122CF20()
    {
        p8 = 0;
        pVtbl = g_00000001417E22B8;
        memset(&nHasBits, 0, 4);
        nCachedSize = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// 0x000000014122CF20
Object_14122CF20* sub_000000014122CF20()
{
    void* pMemory = GetAllocator()->Alloc(0x18, 16);
    if (pMemory)
    {
        return new (pMemory) Object_14122CF20();
    }
    return 0;
}
