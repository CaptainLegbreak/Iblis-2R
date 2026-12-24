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

struct StreamBuffer_1410BE350
{
    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    void* p28;                      // 0x28
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    bool b40;                       // 0x40
    void* pBuffer;                  // 0x48
    unsigned long long nBufferSize; // 0x50
    char pad58;                     // 0x58
    bool bOwnsBuffer;               // 0x59

    int Sync();   // 0x00000001410BE350
};

// Constructor of the file stream buffer: clears the object, runs Sync and, when it succeeds, drops any owned buffer and
// switches to an owned 0x1000-byte buffer to be allocated later, with the six pointers at 0x08 cleared again.
// 0x00000001410BED80
StreamBuffer_1410BE350* sub_00000001410BED80(StreamBuffer_1410BE350* pObject)
{
    pObject->p08 = nullptr;
    pObject->p10 = nullptr;
    pObject->p18 = nullptr;
    pObject->p20 = nullptr;
    pObject->p28 = nullptr;
    pObject->p30 = nullptr;
    pObject->pVtbl = g_00000001416D8568;
    pObject->p38 = nullptr;
    pObject->b40 = false;
    pObject->pBuffer = nullptr;
    pObject->bOwnsBuffer = false;
    if (pObject->Sync() != -1)
    {
        if (pObject->bOwnsBuffer)
        {
            void* pBuffer = pObject->pBuffer;
            IAllocator* pAllocator = GetAllocator();
            if (pBuffer)
                pAllocator->Free(pBuffer);
        }
        pObject->pBuffer = nullptr;
        pObject->bOwnsBuffer = true;
        pObject->nBufferSize = 0x1000;
        pObject->p08 = nullptr;
        pObject->p10 = nullptr;
        pObject->p18 = nullptr;
        pObject->p20 = nullptr;
        pObject->p28 = nullptr;
        pObject->p30 = nullptr;
    }
    return pObject;
}
