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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

inline void FreeBuffer_141142AF0(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

// A stream buffer that reads and writes through a buffer it may own.
struct StreamBuf_141142AF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual int Sync();

    char* pGetBegin;                        // 0x08
    char* pGetNext;                         // 0x10
    char* pGetEnd;                          // 0x18
    char* pPutBegin;                        // 0x20
    char* pPutNext;                         // 0x28
    char* pPutEnd;                          // 0x30
    char a38[0x10];
    char* pBuffer;                          // 0x48
    unsigned long long nBufferSize;         // 0x50
    char cInline;                           // 0x58
    bool bOwnsBuffer;                       // 0x59

    StreamBuf_141142AF0* SetBuf(char* pBuffer, unsigned long long nSize);
};

// Syncs, drops an owned buffer, then uses the given buffer (or the one-character inline buffer when the size is 0).
// 0x0000000141142AF0
StreamBuf_141142AF0* StreamBuf_141142AF0::SetBuf(char* pNewBuffer, unsigned long long nSize)
{
    if (Sync() == -1)
        return 0;
    if (bOwnsBuffer)
        FreeBuffer_141142AF0(pBuffer);
    if (nSize == 0)
    {
        bOwnsBuffer = false;
        pBuffer = &cInline;
        nSize = 0;
    }
    else
    {
        pBuffer = pNewBuffer;
        bOwnsBuffer = pNewBuffer == 0;
    }
    nBufferSize = nSize;
    pGetBegin = 0;
    pGetNext = 0;
    pGetEnd = 0;
    pPutBegin = 0;
    pPutNext = 0;
    pPutEnd = 0;
    return this;
}
