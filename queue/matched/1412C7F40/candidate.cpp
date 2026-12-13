struct Entry_1412C7F40
{
    void* pKey;     // 0x00
    void* pValue;   // 0x08
    char pad10[0x18];
};

struct Queue_1412C7F40
{
    char pad00[0x180];
    Entry_1412C7F40** ppBlocks;     // 0x180
    unsigned long long nMapSize;    // 0x188
    unsigned long long nOffset;     // 0x190
    unsigned long long nSize;       // 0x198
};

// Value of the front entry, or null when the queue is empty (8 entries per block).
// 0x00000001412C7F40
void* sub_00000001412C7F40(Queue_1412C7F40* pQueue)
{
    if (!pQueue->nSize)
        return 0;
    return pQueue->ppBlocks[(pQueue->nOffset >> 3) & (pQueue->nMapSize - 1)][pQueue->nOffset & 7].pValue;
}
