extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
#pragma intrinsic(memcmp)

struct Stream_140DAF380
{
    char* pBase;                            // 0x00
    char* pRead;                            // 0x08
    char* pLimit;                           // 0x10
    char* pEnd;                             // 0x18
    char _unk0x20[0x48 - 0x20];
    int nState;                             // 0x48, negative is an error
    int nVersionA;                          // 0x4C
    int nVersionB;                          // 0x50
};
int sub_0000000140DAF380(Stream_140DAF380* pStream);   // 0x0000000140DAF380
const char* sub_0000000140DAEAD0(Stream_140DAF380* pStream, const char* pFrom, const char* pEnd);   // 0x0000000140DAEAD0
extern const unsigned short g_000000014158E674;   // 0x000000014158E674

inline bool IsStored_140DAF3F0(int nState) { return (unsigned int)(nState - 4) <= 1; }
inline bool IsPacked_140DAF3F0(int nState) { return (unsigned int)(nState - 7) <= 1; }

// Takes in a piece of a packed stream: checks its mark first, then goes from chunk to chunk, copying the stored ones
// and handing the others to the unpacker. Returns how far it got.
// 0x0000000140DAF3F0
const char* sub_0000000140DAF3F0(Stream_140DAF380* pStream, const char* pFrom, const char* pEnd)
{
    if (pStream->nState == 1)
    {
        pStream->nState = memcmp(pFrom, &g_000000014158E674, 2) == 0 ? 2 : -1;
        pFrom += 2;
        pStream->nState = sub_0000000140DAF380(pStream);
    }
    if (pStream->nState < 0)
        return pFrom;
    while (pFrom <= pEnd)
    {
        int nState = pStream->nState;
        if (nState == 2)
        {
            const unsigned short nHead = *(const unsigned short*)pFrom;
            if (nHead == 0)
                pFrom += 2;
            pStream->nState = nHead ? 7 : 4;
            continue;
        }
        if (IsStored_140DAF3F0(nState))
        {
            const unsigned long long nLeft = pEnd - pFrom;
            const unsigned long long nRoom = pStream->pLimit - pStream->pRead;
            const unsigned long long nCount = nLeft >= nRoom ? nRoom : nLeft;
            memcpy(pStream->pRead, pFrom, nCount);
            pStream->pRead += nCount;
            const char* pNext = pFrom + nCount;
            pStream->nState = ((pStream->nState - 4) ^ (int)(nCount & 1)) + 4;
            if (pStream->pRead == pStream->pLimit)
            {
                if (pStream->nState == 5)
                    ++pNext;
                pStream->nState = 3;
            }
            pFrom = pNext;
        }
        else if (IsPacked_140DAF3F0(nState))
            pFrom = sub_0000000140DAEAD0(pStream, pFrom, pEnd);
        if (pStream->nState != 3)
            break;
        pStream->nState = sub_0000000140DAF380(pStream);
    }
    return pFrom;
}
