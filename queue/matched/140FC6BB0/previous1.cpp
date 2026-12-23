// sub_0000000140FC6BB0 sets the count of an array of 0x78-byte entries: shrinking destroys each dropped entry,
// growing reserves first (the requested count when empty, else count + count/2 + 8) and value-initialises the new
// entries. Returns false when the reservation fails or would overflow.
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

typedef void (*Free_0000000140808FE0)(void* pMemory, int nFlags);
extern Free_0000000140808FE0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

struct Entry_14107B6B0
{
    void* pBuffer = 0;              // 0x00
    unsigned int n08 = 0;           // 0x08
    unsigned int n0C = 0;           // 0x0C
    unsigned int n10 = 0;           // 0x10
    unsigned int a14[16] = {};

    ~Entry_14107B6B0()
    {
        if (pBuffer)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pBuffer, 0);
            else
                sub_00000001407E3030(pBuffer, 0);
            pBuffer = 0;
        }
    }
};

struct Array_140FC6810;
void sub_0000000140FC6810(Array_140FC6810* self);   // 0x0000000140FC6810

// An owned array of buffers; its destructor frees them.
struct Array_140FC6810
{
    void* pData = 0;                // 0x00
    unsigned int nCount = 0;        // 0x08
    unsigned int nCapacity = 0;     // 0x0C

    ~Array_140FC6810() { sub_0000000140FC6810(this); }
};

struct Entry_140FC6BB0
{
    struct Pair { int nFirst; int nSecond; Pair() : nFirst(0), nSecond(0) {} } tIds;   // 0x00
    Entry_14107B6B0 tBuffer;        // 0x08
    Array_140FC6810 tList;     // 0x60
    int n70 = 0;                    // 0x70
};

struct Array_140FC6BB0
{
    Entry_140FC6BB0* pData;         // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_0000000140FC6BB0(unsigned int nNewCount);
};

bool sub_0000000140FC6F50(Array_140FC6BB0* pArray, unsigned int nCapacity);   // 0x0000000140FC6F50
// iblis: differs reserves storage for nCapacity entries of this array

// 0x0000000140FC6BB0
bool Array_140FC6BB0::sub_0000000140FC6BB0(unsigned int nNewCount)
{
    unsigned int nOldCount = nCount;
    if (nNewCount < nOldCount)
    {
        Entry_140FC6BB0* pOld = pData;
        long long nIndex = nOldCount;
        for (long long i = (int)(nNewCount - nOldCount); i < 0; ++i)
            pOld[nIndex + i].~Entry_140FC6BB0();

    }
    else if (nNewCount > nOldCount)
    {
        if (nCapacity == 0)
        {
            if (!sub_0000000140FC6F50(this, nNewCount))
                return false;
        }
        else if (nNewCount > nCapacity)
        {
            unsigned int nGrow = !nNewCount ? 8 : nNewCount + 8 + nNewCount / 2;
            if (nGrow < nNewCount || !sub_0000000140FC6F50(this, nGrow))
                return false;
        }
        Entry_140FC6BB0* pBase = pData;
        long long nIndex = nNewCount;
        for (long long i = (int)(nOldCount - nNewCount); i < 0; ++i)
            new (&pBase[nIndex + i]) Entry_140FC6BB0;
    }
    nCount = nNewCount;
    return true;
}
