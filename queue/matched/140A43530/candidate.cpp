struct Range_140A43530
{
    unsigned int nStart;
    unsigned int nCount;
};

struct Vertex_140A43530
{
    void* pData;                // 0x00
    unsigned int nU;            // 0x08
    unsigned int nV;            // 0x0C
};

struct Source_140A43530
{
    void* pData;                // 0x00
    unsigned int nU;            // 0x08
    unsigned int nV;            // 0x0C
    char aUnknown10[8];
};

struct Buffer_140A43530
{
    void* pUnknown00;
    Vertex_140A43530* pVertices;    // 0x08
    void* pUnknown10;
    Range_140A43530* pRanges;       // 0x18
};

// 0x0000000140A43530
void sub_0000000140A43530(void* pUnused, Buffer_140A43530* pBuffer, unsigned int nRange, int nOffset, unsigned int nCount, const Source_140A43530* pSource)
{
    Vertex_140A43530* pDest = pBuffer->pVertices + (unsigned int)(pBuffer->pRanges[nRange].nStart + nOffset);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        pDest[i].pData = pSource[i].pData;
        pDest[i].nU = pSource[i].nU >> 4;
        pDest[i].nV = pSource[i].nV >> 4;
    }
}
