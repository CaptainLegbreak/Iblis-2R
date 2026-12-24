// sub_0000000140F428E0 sets the count of an array of 0x78-byte entries: shrinking destroys each dropped entry,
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
    unsigned int a14[16] = {};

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

struct Array_140F42540;
void sub_0000000140F42540(Array_140F42540* self);   // 0x0000000140F42540

// An owned array of buffers; its destructor frees them.
struct Array_140F42540
{
    void* pData = 0;                // 0x00
    unsigned int nCount = 0;        // 0x08
    unsigned int nCapacity = 0;     // 0x0C

    ~Array_140F42540() { sub_0000000140F42540(this); }
};

struct Entry_140F428E0
{
    struct Pair { int nFirst; int nSecond; Pair() : nFirst(0), nSecond(0) {} } tIds;   // 0x00
    Entry_140FF73E0 tBuffer;        // 0x08
    Array_140F42540 tList;     // 0x60
    int n70 = 0;                    // 0x70
};

struct Array_140F428E0
{
    Entry_140F428E0* pData;         // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_0000000140F428E0(unsigned int nNewCount);
};

bool sub_0000000140F42C80(Array_140F428E0* pArray, unsigned int nCapacity);   // 0x0000000140F42C80
// iblis: differs reserves storage for nCapacity entries of this array

// 0x0000000140F428E0
bool Array_140F428E0::sub_0000000140F428E0(unsigned int nNewCount)
{
    unsigned int nOldCount = nCount;
    if (nNewCount < nOldCount)
    {
        Entry_140F428E0* pOld = pData;
        long long nIndex = nOldCount;
        for (long long i = (int)(nNewCount - nOldCount); i < 0; ++i)
            pOld[nIndex + i].~Entry_140F428E0();

    }
    else if (nNewCount > nOldCount)
    {
        if (nCapacity == 0)
        {
            if (!sub_0000000140F42C80(this, nNewCount))
                return false;
        }
        else if (nNewCount > nCapacity)
        {
            unsigned int nGrow = !nNewCount ? 8 : nNewCount + 8 + nNewCount / 2;
            if (nGrow < nNewCount || !sub_0000000140F42C80(this, nGrow))
                return false;
        }
        Entry_140F428E0* pBase = pData;
        long long nIndex = nNewCount;
        for (long long i = (int)(nOldCount - nNewCount); i < 0; ++i)
            new (&pBase[nIndex + i]) Entry_140F428E0;
    }
    nCount = nNewCount;
    return true;
}
