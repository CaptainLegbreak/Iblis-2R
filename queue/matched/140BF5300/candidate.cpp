// Records the write position and, for a growable buffer, reallocates it so nNeeded more bytes fit (doubling the
// capacity as often as needed). Returns false when the buffer is fixed or the reallocation fails.
void* sub_000000014157A9FC(void* pMemory, long long nSize);   // 0x000000014157A9FC
// iblis: differs realloc-style: the result is tested for null and stored as the new buffer here

struct Buffer_140BF5300
{
    unsigned char pad00[0x18];
    char* pCursor;      // 0x18
    char* pBegin;       // 0x20
    char* pEnd;         // 0x28
    int bGrowable;      // 0x30
};

struct stbi__zbuf;

// 0x0000000140BF5300
int stbi__zexpand(stbi__zbuf* z, char* pCursor, int nNeeded)
{
    Buffer_140BF5300* pBuffer = (Buffer_140BF5300*)z;
    pBuffer->pCursor = pCursor;
    if (!pBuffer->bGrowable)
        return 0;
    int nUsed = (int)(pCursor - pBuffer->pBegin);
    int nCapacity = (int)(pBuffer->pEnd - pBuffer->pBegin);
    if (nUsed + nNeeded > nCapacity)
    {
        do
            nCapacity += nCapacity;
        while (nUsed + nNeeded > nCapacity);
    }
    char* pNew = (char*)sub_000000014157A9FC(pBuffer->pBegin, nCapacity);
    if (!pNew)
        return 0;
    pBuffer->pBegin = pNew;
    pBuffer->pCursor = pNew + nUsed;
    pBuffer->pEnd = pNew + nCapacity;
    return 1;
}
