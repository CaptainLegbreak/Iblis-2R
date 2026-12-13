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

struct Object_1411CBA30
{
    const void* pVtbl;                      // 0x00
    char tMetadata08[0x20 - 0x08];          // 0x08
    char tString20[0x48 - 0x20];            // 0x20
    void* pBuffer;                          // 0x48
};

extern const char g_00000001417D4090[];   // 0x00000001417D4090
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_00000001411CBAB0(Object_1411CBA30* pThis);   // 0x00000001411CBAB0
void sub_0000000140724520(void* pString);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

// Destructor: runs the shared cleanup, frees the +0x48 buffer through the default allocator, destroys the string at +0x20 and the metadata at +8, then drops to the base vtable.
// 0x00000001411CBA30
void sub_00000001411CBA30(Object_1411CBA30* pThis)
{
    pThis->pVtbl = g_00000001417D4090;
    sub_00000001411CBAB0(pThis);
    void* pBuffer = pThis->pBuffer;
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
    sub_0000000140724520(pThis->tString20);
    sub_0000000140A7CCF0(pThis->tMetadata08);
    pThis->pVtbl = g_000000014176C5F0;
}
