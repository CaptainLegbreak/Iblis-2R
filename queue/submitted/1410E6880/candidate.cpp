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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees a block through the installed free hook, or the default free when none is installed.
inline void FreeBlock_1410E6880(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

extern const char g_00000001417BD2D8[];   // 0x00000001417BD2D8
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0

struct Object_1410E6880
{
    const void* pVtbl;      // 0x00
    char a08[0x30];
    void* pBlock38;         // 0x38
    char a40[8];
    void* pBlock48;         // 0x48
    char a50[8];
    void* pBlock58;         // 0x58
};

// Scalar deleting destructor: frees the three owned blocks (last member first), restores the base vtable, then
// frees the object when bit 0 of the flags is set.
// 0x00000001410E6880
Object_1410E6880* sub_00000001410E6880(Object_1410E6880* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417BD2D8;
    if (pThis->pBlock58)
    {
        FreeBlock_1410E6880(pThis->pBlock58);
        pThis->pBlock58 = nullptr;
    }
    if (pThis->pBlock48)
    {
        FreeBlock_1410E6880(pThis->pBlock48);
        pThis->pBlock48 = nullptr;
    }
    if (pThis->pBlock38)
    {
        FreeBlock_1410E6880(pThis->pBlock38);
        pThis->pBlock38 = nullptr;
    }
    pThis->pVtbl = g_000000014171B3F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
