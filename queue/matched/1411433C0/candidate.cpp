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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417C5B70[];   // 0x00000001417C5B70

struct StreamBuffer_141142990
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

    int Sync();   // 0x0000000141142990
};

// Constructor of the file stream buffer: clears the object, runs Sync and, when it succeeds, drops any owned buffer and
// switches to an owned 0x1000-byte buffer to be allocated later, with the six pointers at 0x08 cleared again.
// 0x00000001411433C0
StreamBuffer_141142990* sub_00000001411433C0(StreamBuffer_141142990* pObject)
{
    pObject->p08 = nullptr;
    pObject->p10 = nullptr;
    pObject->p18 = nullptr;
    pObject->p20 = nullptr;
    pObject->p28 = nullptr;
    pObject->p30 = nullptr;
    pObject->pVtbl = g_00000001417C5B70;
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
