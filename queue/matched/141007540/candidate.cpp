struct Value_141007540 { float x, y, z, w; };
struct Element_141007540
{
    int nKey;                               // 0x00
    int nType;                              // 0x04
    int aRest[3];                           // 0x08
};
struct Layout_141007540
{
    void* p00;                              // 0x00
    Element_141007540* pElements;          // 0x08
    unsigned int nCount;                    // 0x10
};
struct Stream_141007540
{
    unsigned char* pData;                   // 0x00
    unsigned int n08;                       // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Shape_141007540
{
    char pad00[0x78];
    Element_141007540* pChannels;          // 0x78
    unsigned int nChannels;                 // 0x80
};
struct Model_141007540
{
    char pad00[0x10];
    void* pLoaded;                          // 0x10
    char pad18[0x20];
    Shape_141007540* pShape;               // 0x38
};
struct Buffer_141007540
{
    char pad00[0x38];
    Layout_141007540* pLayout;             // 0x38
    unsigned char* pStreams;                // 0x40
    unsigned int n48;                       // 0x48
    unsigned int nStreamSize;               // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nVertices;                 // 0x54
};
struct Mesh_141007540
{
    char pad00[0x98];
    Model_141007540* pModel;               // 0x98
    char padA0[0x10];
    Buffer_141007540* pBuffer;             // 0xB0
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Output_141007540
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
__forceinline unsigned int Find_141007540(const Layout_141007540* pLayout, int nKey)
{
    for (unsigned int i = 0; i < pLayout->nCount; ++i)
        if (nKey == pLayout->pElements[i].nKey)
            return i;
    return g_0000000141C48F60;
}
// A strided run of vertex data.
struct Span_141007540
{
    const unsigned char* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Span_141007540(const unsigned char* p, unsigned int nNumber, unsigned int nStep) : pData(p), nCount(nNumber), nStride(nStep) {}
    __forceinline bool IsValid() const { return pData && nCount; }
    __forceinline const Value_141007540& operator[](unsigned int i) const { return *(const Value_141007540*)(pData + nStride * i); }
};
__forceinline Span_141007540 GetSpan_141007540(const Buffer_141007540* pBuffer, unsigned int nElement)
{
    const Stream_141007540* pStream = (const Stream_141007540*)(pBuffer->pStreams + nElement * pBuffer->nStreamSize);
    unsigned int nStride = pStream->nStride;
    if (nStride >= 1 && nStride < sizeof(Value_141007540))
        return Span_141007540(nullptr, 0, 0);
    return Span_141007540(pStream->pData + pStream->nStride * pBuffer->nFirst, pBuffer->nVertices, pStream->nStride);
}
// Copies one vertex channel of a mesh into tOut; false when the mesh does not have it in this form.
// 0x0000000141007540
bool sub_0000000141007540(Output_141007540& tOut, unsigned int nChannel, const Mesh_141007540& tMesh, int nType)
{
    const Model_141007540* pModel = tMesh.pModel;
    if (!pModel || !pModel->pLoaded)
        return false;
    bool bCopied = false;
    if (const Buffer_141007540* pBuffer = tMesh.pBuffer)
    {
        const Shape_141007540* pShape = pModel->pShape;
        if (nChannel >= pShape->nChannels)
            return false;
        unsigned int nElement = Find_141007540(pBuffer->pLayout, pShape->pChannels[nChannel].nKey);
        if (nElement != (unsigned int)g_0000000141C48F60 && pBuffer->pLayout->pElements[nElement].nType == nType)
        {
            Span_141007540 tSpan = GetSpan_141007540(pBuffer, nElement);
            if (tSpan.IsValid())
            {
                for (unsigned int i = 0; i < tOut.nCount; ++i)
                    { const Value_141007540 tValue = tSpan[i]; *(Value_141007540*)(tOut.pData + i * tOut.nStride) = tValue; }
                bCopied = true;
            }
        }
    }
    return bCopied;
}


