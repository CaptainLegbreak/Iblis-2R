// 0x0000000140097640  grows a byte buffer by half again, or to fit the bytes about to be written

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

// Inlined from the allocator's file by LTCG; its caller 0x140BB4A70 is verified with the same body.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void* sub_000000014157A9FC(void* pMemory, unsigned long long nSize);   // 0x000000014157A9FC
// iblis: differs this is realloc: the new block it returns is stored as the buffer
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs this is free: the block to release is passed in rcx

struct Buffer_0000000140097640
{
    void* pFirst;
    void* pLast;
    char* pBegin;
    char* pCurrent;
    char* pEnd;
    unsigned long long nInitialCapacity;

    unsigned long long GetSize() const { return pCurrent - pBegin; }
    unsigned long long GetCapacity() const { return pEnd - pBegin; }
};

template <typename T>
inline const T& Max(const T& a, const T& b)
{
    return b >= a ? b : a;
}

inline void* Buffer_Realloc(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        sub_000000014157AA04(pMemory);
        return nullptr;
    }
    return sub_000000014157A9FC(pMemory, nSize);
}

inline unsigned long long Buffer_GetNextCapacity(Buffer_0000000140097640* pBuffer)
{
    if (!pBuffer->pBegin)
    {
        if (!pBuffer->pFirst)
        {
            void* pBlock = GetAllocator()->Alloc(1, 16);
            pBuffer->pFirst = pBlock;
            pBuffer->pLast = pBlock;
        }
        return pBuffer->nInitialCapacity;
    }
    const unsigned long long nOldCapacity = pBuffer->GetCapacity();
    return (nOldCapacity + 1) / 2 + nOldCapacity;
}

// 0x0000000140097640
void sub_0000000140097640(Buffer_0000000140097640* pBuffer, unsigned long long nCount)
{
    const unsigned long long nCapacity = Buffer_GetNextCapacity(pBuffer);

    const unsigned long long nSize = pBuffer->GetSize();
    nCount = Max(nSize + nCount, nCapacity);

    char* pMemory = static_cast<char*>(Buffer_Realloc(pBuffer->pBegin, nCount));
    pBuffer->pBegin = pMemory;
    pBuffer->pCurrent = pMemory + nSize;
    pBuffer->pEnd = pMemory + nCount;
}
