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

struct HINSTANCE__;
extern "C" __declspec(dllimport) int FreeLibrary(HINSTANCE__* hLibModule);

extern const char g_0000000141769930[];   // 0x0000000141769930
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Library_140A3B310
{
    const void* pVtbl;                      // 0x00
    unsigned char pad08[0x70 - 0x08];
    HINSTANCE__* hModule;                   // 0x70
};

// Scalar deleting destructor: unloads the module, resets to the base vtable, then frees through the default allocator when bit 0 is set.
// 0x0000000140A3B310
Library_140A3B310* sub_0000000140A3B310(Library_140A3B310* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141769930;
    if (pThis->hModule)
        FreeLibrary(pThis->hModule);
    pThis->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
