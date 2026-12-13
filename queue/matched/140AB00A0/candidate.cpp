template <typename T>
inline const T& Min_0000000140AB00A0(const T& a, const T& b)
{
    return (b < a) ? b : a;
}

struct Reader_0000000140AB00A0
{
    void* p0;                          // 0x00
    char* pData;                       // 0x08
    int nSize;                         // 0x10
    int nChunk;                        // 0x14
    int nPos;                          // 0x18
    int nLast;                         // 0x1C
    bool Next(char** ppOut, int* pnSize);
};

// 0x0000000140AB00A0
bool Reader_0000000140AB00A0::Next(char** ppOut, int* pnSize)
{
    if (nPos < nSize)
    {
        int nLeft = nSize - nPos;
        nLast = Min_0000000140AB00A0(nChunk, nLeft);
        *ppOut = pData + nPos;
        *pnSize = nLast;
        nPos += nLast;
        return true;
    }
    nLast = 0;
    return false;
}
