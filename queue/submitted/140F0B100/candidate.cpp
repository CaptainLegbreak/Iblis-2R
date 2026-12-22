struct Buffer_0000000140F0C530
{
    void* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};
bool sub_0000000140F0C530(Buffer_0000000140F0C530* pBuffer, unsigned int nCapacity);   // 0x0000000140F0C530

// A list of buffers, one per index.
struct BufferList_140F0BFA0
{
    Buffer_0000000140F0C530* pItems;        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140F0BFA0(BufferList_140F0BFA0* pList, unsigned int nCount);   // 0x0000000140F0BFA0

inline bool ResizeBuffer(Buffer_0000000140F0C530* pBuffer, unsigned int nSize)
{
    if (nSize > pBuffer->nSize)
    {
        unsigned int nCapacity = pBuffer->nCapacity;
        if (!nCapacity)
        {
            if (!sub_0000000140F0C530(pBuffer, nSize))
                return false;
        }
        else if (nSize > nCapacity)
        {
            unsigned int nGrown;
            if (!nSize)
                nGrown = nSize + 8;
            else
            {
                nGrown = nSize + 8 + (nSize >> 1);
                if (nGrown < nSize)
                    return false;
            }
            if (!sub_0000000140F0C530(pBuffer, nGrown))
                return false;
        }
    }
    pBuffer->nSize = nSize;
    return true;
}

// Per-stride storage: element size and, in its inline area, one buffer list per stride.
struct Pool_140F0B100
{
    char pad00[0x10];
    unsigned int nElementSize;              // 0x10
    char pad14[0x78 - 0x14];
    unsigned char aInline[8];               // 0x78

    BufferList_140F0BFA0* Lists()
    {
        return reinterpret_cast<BufferList_140F0BFA0*>((reinterpret_cast<unsigned long long>(this) + 0x7F) & ~7ull);
    }
};

// The address of slot nSlot of entry nIndex in the lists for stride nStride, growing the list (and each new entry's
// buffer to the stride's size) when needed; null when memory runs out.
// 0x0000000140F0B100
unsigned char* sub_0000000140F0B100(Pool_140F0B100* pPool, unsigned int nStride, unsigned int nIndex, unsigned int nSlot)
{
    BufferList_140F0BFA0* pList = &pPool->Lists()[nStride - 1];
    unsigned int nOld = pList->nCount;
    if (nIndex >= nOld)
    {
        if (!sub_0000000140F0BFA0(pList, nIndex + 1))
            return nullptr;
        for (unsigned int i = nOld; i < pList->nCount; ++i)
        {
            if (!ResizeBuffer(&pList->pItems[i], nStride * pPool->nElementSize))
            {
                sub_0000000140F0BFA0(pList, nOld);
                return nullptr;
            }
        }
    }
    return static_cast<unsigned char*>(pList->pItems[nIndex].pData) + nStride * nSlot;
}
