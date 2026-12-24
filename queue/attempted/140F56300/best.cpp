struct Buffer_14077C8A0;
bool sub_00000001407792A0(Buffer_14077C8A0* pThis, unsigned int nCapacity);   // 0x00000001407792A0

struct Buffer_14077C8A0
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
                if (!sub_00000001407792A0(this, nCount))
                    return false;
            }
            else if (nCapacity < nCount)
            {
                if (!sub_00000001407792A0(this, nCount + nCount / 2 + 8))
                    return false;
            }
        }
        nSize = nCount;
        return true;
    }
};

struct Pair_140F56300
{
    float x;
    float y;
};

struct Source_140F56300;
Pair_140F56300* sub_0000000140FC3D60(Source_140F56300* pSource, Pair_140F56300* pOut);   // 0x0000000140FC3D60

struct Object_140F56300
{
    char pad0[0x10];
    char aSource[0x8];              // 0x10
    Pair_140F56300 tValue;          // 0x18
    int n20;                        // 0x20
    int n24;                        // 0x24
    Buffer_14077C8A0 tFirst;        // 0x28
    Buffer_14077C8A0 tSecond;       // 0x38

    bool Reset(bool bOn);
};

// Sets two two-entry tables to (0, 1) and (0, bOn ? 1 : 0), then refreshes the cached value.
// 0x0000000140F56300
bool Object_140F56300::Reset(bool bOn)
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
    Pair_140F56300 tPair;
    tValue = *sub_0000000140FC3D60((Source_140F56300*)aSource, &tPair);
    return true;
}
