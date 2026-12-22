struct Buffer_1407ED9C0;
bool sub_00000001407EA3C0(Buffer_1407ED9C0* pThis, unsigned int nCapacity);   // 0x00000001407EA3C0

struct Buffer_1407ED9C0
{
    float* pData;                   // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool Resize(unsigned int nCount)
    {
        if (nSize <= nCount - 1)
        {
            if (nCapacity == 0)
            {
                if (!sub_00000001407EA3C0(this, nCount))
                    return false;
            }
            else if (nCapacity < nCount)
            {
                if (!sub_00000001407EA3C0(this, nCount + nCount / 2 + 8))
                    return false;
            }
        }
        nSize = nCount;
        return true;
    }
};

struct Pair_140FDA5D0
{
    float x;
    float y;
};

struct Source_140FDA5D0;
Pair_140FDA5D0* sub_0000000141048030(Source_140FDA5D0* pSource, Pair_140FDA5D0* pOut);   // 0x0000000141048030

struct Object_140FDA5D0
{
    char pad0[0x10];
    char aSource[0x8];              // 0x10
    Pair_140FDA5D0 tValue;          // 0x18
    int n20;                        // 0x20
    int n24;                        // 0x24
    Buffer_1407ED9C0 tFirst;        // 0x28
    Buffer_1407ED9C0 tSecond;       // 0x38

    bool Reset(bool bOn);
};

// Sets two two-entry tables to (0, 1) and (0, bOn ? 1 : 0), then refreshes the cached value.
// 0x0000000140FDA5D0
bool Object_140FDA5D0::Reset(bool bOn)
{
    n24 = 1;
    n20 = 1;
    if (!tFirst.Resize(2))
        return false;
    if (!tSecond.Resize(2))
        return false;
    tFirst.pData[0] = 0.0f;
    tFirst.pData[1] = 1.0f;
    tSecond.pData[0] = 0.0f;
    tSecond.pData[1] = bOn ? 1.0f : 0.0f;
    Pair_140FDA5D0 tPair;
    tValue = *sub_0000000141048030((Source_140FDA5D0*)aSource, &tPair);
    return true;
}
