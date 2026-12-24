// Source by chat 2r-fr7q (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// 0x0000000140FF73E0  sets the count of an array of 0x58-byte entries: shrinking frees each dropped entry's buffer,
// growing reserves first (the requested count when empty, else count + count/2 + 8) and value-initialises the new
// entries. Returns false when the reservation fails or would overflow.
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

struct Entry_140FF73E0
{
    void* pBuffer = 0;              // 0x00
    unsigned int n08 = 0;           // 0x08
    unsigned int n0C = 0;           // 0x0C
    unsigned int n10 = 0;           // 0x10
    unsigned int a14[16] = {};      // 0x14

    ~Entry_140FF73E0()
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

struct Array_140FF73E0
{
    Entry_140FF73E0* pData;         // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_0000000140FF73E0(unsigned int nNewCount);
};

bool sub_0000000140FF7510(Array_140FF73E0* pArray, unsigned int nCapacity);   // 0x0000000140FF7510
// iblis: differs reserves storage for nCapacity entries of this array

// 0x0000000140FF73E0
bool Array_140FF73E0::sub_0000000140FF73E0(unsigned int nNewCount)
{
    unsigned int nOldCount = nCount;
    if (nNewCount < nOldCount)
    {
        long long nDiff = (int)(nNewCount - nOldCount);
        if (nDiff < 0)
        {
            Entry_140FF73E0* pEntry = &pData[nOldCount + nDiff];
            for (long long i = -nDiff; i; --i, ++pEntry)
                pEntry->~Entry_140FF73E0();
        }
    }
    else if (nNewCount > nOldCount)
    {
        if (nCapacity == 0)
        {
            if (!sub_0000000140FF7510(this, nNewCount))
                return false;
        }
        else if (nNewCount > nCapacity)
        {
            unsigned int nGrow = !nNewCount ? 8 : nNewCount + 8 + nNewCount / 2;
            if (nGrow < nNewCount || !sub_0000000140FF7510(this, nGrow))
                return false;
        }
        Entry_140FF73E0* pBase = pData;
        long long nIndex = nNewCount;
        for (long long i = (int)(nOldCount - nNewCount); i < 0; ++i)
            new (&pBase[nIndex + i]) Entry_140FF73E0;
    }
    nCount = nNewCount;
    return true;
}
