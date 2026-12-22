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
void sub_0000000140F5BEE0(void* pMember);   // 0x0000000140F5BEE0

extern const char g_00000001417AFC30[];   // 0x00000001417AFC30

struct Object_140F046A0
{
    const void* pVtbl;              // 0x00
    char unk0x08[8];
    void* pAt10;                    // 0x10
    char unk0x18[0x10];
    void* pAt28;                    // 0x28
    char unk0x30[0x10];
    void* pAt40;                    // 0x40
};

// Scalar deleting destructor: clears the pointer at 0x40, destroys the member at 0x28, frees the block at 0x10
// through the free hook, then frees the object when bit 0 is set.
// 0x0000000140F046A0
Object_140F046A0* sub_0000000140F046A0(Object_140F046A0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417AFC30;
    if (pThis->pAt40)
        pThis->pAt40 = 0;
    if (pThis->pAt28)
    {
        sub_0000000140F5BEE0(pThis->pAt28);
        pThis->pAt28 = 0;
    }
    if (pThis->pAt10)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pAt10, 0);
        else
            sub_00000001407E3030(pThis->pAt10, 0);
        pThis->pAt10 = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
