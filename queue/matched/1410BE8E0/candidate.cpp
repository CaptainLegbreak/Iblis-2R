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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416D8568[];   // 0x00000001416D8568
extern const char g_0000000141645B20[];   // 0x0000000141645B20

struct FileBuffer_1410BEBE0
{
    FileBuffer_1410BEBE0* Close();   // 0x00000001410BEBE0
    const void* pVtbl;              // 0x00
    char pad08[0x40];               // 0x08
    void* pBuffer;                  // 0x48
    char pad50[9];                  // 0x50
    bool bOwnsBuffer;               // 0x59
};


// 0x00000001410BE8E0
// Destructor body: runs the cleanup at 0x1410BEBE0, frees the buffer when owned, then drops to the base vtable.
void sub_00000001410BE8E0(void* pObjectArg)
{
    FileBuffer_1410BEBE0* pObject = (FileBuffer_1410BEBE0*)pObjectArg;
    pObject->pVtbl = g_00000001416D8568;
    pObject->Close();
    if (pObject->bOwnsBuffer)
    {
        void* pBuffer = pObject->pBuffer;
        IAllocator* pAllocator = GetAllocator();
        if (pBuffer)
            pAllocator->Free(pBuffer);
    }
    pObject->pVtbl = g_0000000141645B20;
}
