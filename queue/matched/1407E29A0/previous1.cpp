
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

struct Buffer_1407E29A0
{
    void* p0;                               // 0x00
    void* pData;                            // 0x08
};

// 0x00000001407E29A0
Buffer_1407E29A0* sub_00000001407E29A0(Buffer_1407E29A0* pBuffer)
{
    void* pData = pBuffer->pData;
    IAllocator* pAllocator = GetAllocator();
    if (pData)
        pAllocator->Free(pData);
    GetAllocator()->Free(pBuffer);
    return pBuffer;
}
