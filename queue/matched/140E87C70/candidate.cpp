// 0x0000000140E87C70  sets the count of an array of 0x10-byte entries: shrinking frees each dropped entry's buffer,
// growing reserves first (the requested count when empty, else count + count/2 + 8) and value-initialises the new
// entries. Returns false when the reservation fails or would overflow.
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

struct Entry_140E87C70
{
    void* pBuffer = 0;              // 0x00
    unsigned long long n08 = 0;     // 0x08

    ~Entry_140E87C70()
    {
        if (pBuffer)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pBuffer, 0);
            else
                sub_0000000140771F10(pBuffer, 0);
            pBuffer = 0;
        }
    }
};

struct Array_140E87C70
{
    Entry_140E87C70* pData;         // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_0000000140E87C70(unsigned int nNewCount);
};

bool sub_00000001407A5400(Array_140E87C70* pArray, unsigned int nCapacity);   // 0x00000001407A5400
// iblis: differs reserves storage for nCapacity entries of this array

// 0x0000000140E87C70
bool Array_140E87C70::sub_0000000140E87C70(unsigned int nNewCount)
{
    unsigned int nOldCount = nCount;
    if (nNewCount < nOldCount)
    {
        long long nDiff = (int)(nNewCount - nOldCount);
        if (nDiff < 0)
        {
            Entry_140E87C70* pEntry = &pData[nOldCount + nDiff];
            long long i = -nDiff;
            do
            {
                pEntry->~Entry_140E87C70();
                ++pEntry;
            } while (--i);
        }
    }
    else if (nNewCount > nOldCount)
    {
        if (nCapacity == 0)
        {
            if (!sub_00000001407A5400(this, nNewCount))
                return false;
        }
        else if (nNewCount > nCapacity)
        {
            unsigned int nGrow = !nNewCount ? 8 : nNewCount + 8 + nNewCount / 2;
            if (nGrow < nNewCount || !sub_00000001407A5400(this, nGrow))
                return false;
        }
        long long nDiff = (int)(nOldCount - nNewCount);
        struct { long long v; } tIndex = {nNewCount};
        long long& nIndex = tIndex.v;
        if (nDiff < 0)
        {
            nIndex += nDiff;
            nDiff = -nDiff;
            Entry_140E87C70* pEntry = &pData[nIndex];
            do
            {
                new (pEntry) Entry_140E87C70;
                ++pEntry;
            } while (--nDiff);
        }
    }
    nCount = nNewCount;
    return true;
}
