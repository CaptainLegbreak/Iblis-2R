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

struct Message_141147350
{
    void SharedDtor();   // 0x0000000141147350
    const void* pVtbl;                      // 0x00
    char tMetadata08[0x20 - 0x08];          // 0x08
    char tString20[0x48 - 0x20];            // 0x20
    void* pBuffer;                          // 0x48
};

extern const char g_00000001416E6B38[];   // 0x00000001416E6B38
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0

// Destructor: runs the shared cleanup, frees the +0x48 buffer through the default allocator, destroys the string at +0x20 and the metadata at +8, then drops to the base vtable.
// 0x00000001411472D0
void sub_00000001411472D0(Message_141147350* pThis)
{
    pThis->pVtbl = g_00000001416E6B38;
    pThis->SharedDtor();
    void* pBuffer = pThis->pBuffer;
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
    sub_00000001406B4820((Array_1406B4820*)pThis->tString20);
    sub_0000000140A02FE0(pThis->tMetadata08);
    pThis->pVtbl = g_000000014167F0C8;
}
