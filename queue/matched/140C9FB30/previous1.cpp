// 0x0000000140C9FB30  lane 2r-djd1
// Runs the shared teardown, then frees the block held at +0x10: first its data through the
// default allocator, then the block itself through the allocator at 0x141D0B100.

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_00000001407D0100();   // 0x00000001407D0100

struct Block_140C9FB30
{
    void* pData;                                // 0x00
};

struct Object_140C9FB30
{
    char pad00[0x10];
    Block_140C9FB30* pBlock;                    // 0x10

    void Release();
};

// 0x0000000140C9FB30
void Object_140C9FB30::Release()
{
    Block_140C9FB30* pOld = pBlock;
    sub_00000001407D0100();
    if (!pOld)
        return;
    void* pData = pOld->pData;
    if (pData)
        GetAllocator()->Free(pData);
    reinterpret_cast<IAllocator*>(g_0000000141D0B100)->Free(pOld);
}
