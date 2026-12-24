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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

inline void FreeMemory(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct IStream_140768AA0
{
    virtual int Read(void* pContext, int nSize);
};

// 0x0000000140768AA0
int sub_0000000140768AA0(IStream_140768AA0* pStream, void* pContext, unsigned long long nSize, char** ppBuffer)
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
