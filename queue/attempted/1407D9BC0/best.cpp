// Reads nSize bytes from a stream into a freshly allocated, zero-terminated buffer (any old buffer is freed first).
// Returns 0, the stream's error, or -2 when the size is too big or the allocation fails.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

inline void FreeMemory(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct IStream_1407D9BC0
{
    virtual int Read(void* pContext, int nSize);
};

// 0x00000001407D9BC0
int sub_00000001407D9BC0(IStream_1407D9BC0* pStream, void* pContext, unsigned long long nSize, char** ppBuffer)
{
    FreeMemory(*ppBuffer);
    *ppBuffer = nullptr;
    if (nSize > 20000000)
        return -2;
    long long nAlloc = (int)nSize + 1;
    if ((unsigned long long)(nAlloc - 1) > 0x7FFFFFFF)
        return -2;
    char* pBuffer = static_cast<char*>(GetAllocator()->Allocate(nAlloc, 16));
    *ppBuffer = pBuffer;
    if (!pBuffer)
        return -2;
    int nResult = pStream->Read(pContext, (int)nSize);
    if (nResult)
    {
        FreeMemory(*ppBuffer);
        *ppBuffer = nullptr;
        return nResult;
    }
    (*ppBuffer)[(int)nSize] = 0;
    return 0;
}
