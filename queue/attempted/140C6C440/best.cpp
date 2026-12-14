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

inline void Delete_140C6C440(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140C6C440
{
    char aUnk00[0x20];                          // 0x00
    void* pData;                                // 0x20
    long long nSize;                            // 0x28
    long long nCapacity;                        // 0x30

    ~Buffer_140C6C440()
    {
        if (nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(pData);
    }
};

// 0x0000000140C6C440
Buffer_140C6C440* sub_0000000140C6C440(Buffer_140C6C440* pBuffer, unsigned int nFlags)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (nFlags & 1)
        Delete_140C6C440(pBuffer);
    return pBuffer;
}
