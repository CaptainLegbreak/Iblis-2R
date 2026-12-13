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

void sub_0000000140B2D7B0(void* pHandle);   // 0x0000000140B2D7B0
IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_0000000140B1B1B0
{
    void* pHandle;
    void* pData;
    char pad10[8];
    long long nCapacity;
};

// Releases a buffer: drops its handle, frees its data when it owns it (capacity not negative), then frees the buffer.
// 0x0000000140B1B1B0
void sub_0000000140B1B1B0(void* pThis, Buffer_0000000140B1B1B0* pBuffer)
{
    if (!pBuffer)
        return;
    sub_0000000140B2D7B0(pBuffer->pHandle);
    pBuffer->pHandle = nullptr;
    if (pBuffer->nCapacity >= 0)
        sub_0000000140BB4BD0()->Free(pBuffer->pData);
    GetAllocator()->Free(pBuffer);
}
