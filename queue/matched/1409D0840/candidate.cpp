struct Range_1409D0840
{
    unsigned int nStart;
    unsigned int nCount;
};

struct Vertex_1409D0840
{
    void* pData;                // 0x00
    unsigned int nU;            // 0x08
    unsigned int nV;            // 0x0C
};

struct Source_1409D0840
{
    void* pData;                // 0x00
    unsigned int nU;            // 0x08
    unsigned int nV;            // 0x0C
    char aUnknown10[8];
};

struct Buffer_1409D0840
{
    void* pUnknown00;
    Vertex_1409D0840* pVertices;    // 0x08
    void* pUnknown10;
    Range_1409D0840* pRanges;       // 0x18
};

// 0x00000001409D0840
void sub_00000001409D0840(void* pUnused, Buffer_1409D0840* pBuffer, unsigned int nRange, int nOffset, unsigned int nCount, const Source_1409D0840* pSource)
{
    Vertex_1409D0840* pDest = pBuffer->pVertices + (unsigned int)(pBuffer->pRanges[nRange].nStart + nOffset);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        pDest[i].pData = pSource[i].pData;
        pDest[i].nU = pSource[i].nU >> 4;
        pDest[i].nV = pSource[i].nV >> 4;
    }
}
