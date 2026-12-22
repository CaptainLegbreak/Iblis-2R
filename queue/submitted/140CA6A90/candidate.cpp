// Reads nSize bytes at nOffset through the file's window: copies what the current window holds, otherwise moves the
// window (asking the source to prefetch the 128 KB block first when the offset is outside the prefetched range).
// Returns 0, or -1 for a bad request.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Source_140CA6A90
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Prefetch(unsigned long long nOffset);   // +0x38
};

struct File_140CA6A90
{
    char pad00[8];
    Source_140CA6A90* pSource;              // 0x08
    unsigned int nSize;                     // 0x10
    char pad14[4];
    char* pWindow;                          // 0x18
    unsigned int nWindowStart;              // 0x20
    unsigned int nWindowSize;               // 0x24
    char pad28[8];
    unsigned int nPrefetchStart;            // 0x30
    unsigned int nPrefetchSize;             // 0x34
};
void sub_0000000140CA6940(File_140CA6A90* pFile, bool bPrefetched);   // 0x0000000140CA6940

// 0x0000000140CA6A90
int sub_0000000140CA6A90(File_140CA6A90* pFile, long long nOffset, int nSize, char* pDest)
{
    if (!pFile->pSource || nOffset < 0 || nOffset >= pFile->nSize || nSize < 0)
        return -1;
    if (nSize == 0)
        return 0;
    do
    {
        if (nOffset >= pFile->nWindowStart && nOffset < pFile->nWindowSize + pFile->nWindowStart)
        {
            unsigned int nAt = (unsigned int)nOffset - pFile->nWindowStart;
            unsigned int nAvail = pFile->nWindowSize - nAt;
            unsigned int nCount = (unsigned int)nSize < nAvail ? (unsigned int)nSize : nAvail;
            nSize -= nCount;
            memcpy(pDest, pFile->pWindow + nAt, nCount);
            pDest += nCount;
            nOffset += nCount;
        }
        else
        {
            if (nOffset < pFile->nPrefetchStart || nOffset >= pFile->nPrefetchStart + pFile->nPrefetchSize)
            {
                pFile->pSource->Prefetch(nOffset & 0xFFFE0000u);
                sub_0000000140CA6940(pFile, true);
            }
            sub_0000000140CA6940(pFile, false);
        }
    } while (nSize > 0);
    return 0;
}
