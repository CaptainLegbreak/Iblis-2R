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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417C5B70[];   // 0x00000001417C5B70
extern const char g_0000000141732180[];   // 0x0000000141732180

struct FileBuffer_141143220
{
    FileBuffer_141143220* Close();   // 0x0000000141143220
    const void* pVtbl;              // 0x00
    char pad08[0x40];               // 0x08
    void* pBuffer;                  // 0x48
    char pad50[9];                  // 0x50
    bool bOwnsBuffer;               // 0x59
};


// 0x0000000141142F20
// Destructor body: runs the cleanup at 0x141143220, frees the buffer when owned, then drops to the base vtable.
void sub_0000000141142F20(void* pObjectArg)
{
    FileBuffer_141143220* pObject = (FileBuffer_141143220*)pObjectArg;
    pObject->pVtbl = g_00000001417C5B70;
    pObject->Close();
    if (pObject->bOwnsBuffer)
    {
        void* pBuffer = pObject->pBuffer;
        IAllocator* pAllocator = GetAllocator();
        if (pBuffer)
            pAllocator->Free(pBuffer);
    }
    pObject->pVtbl = g_0000000141732180;
}
