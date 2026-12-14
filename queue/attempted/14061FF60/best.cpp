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

inline void Delete_14061FF60(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_14061FF60
{
    void* pUnk00;                               // 0x00
    void* pData;                                // 0x08
    long long nSize;                            // 0x10
    long long nCapacity;                        // 0x18

    ~Buffer_14061FF60()
    {
        if (nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(pData);
    }
};

// 0x000000014061FF60
Buffer_14061FF60* sub_000000014061FF60(Buffer_14061FF60* pBuffer, unsigned int nFlags)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (nFlags & 1)
        Delete_14061FF60(pBuffer);
    return pBuffer;
}
