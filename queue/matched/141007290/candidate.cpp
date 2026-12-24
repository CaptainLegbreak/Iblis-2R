typedef unsigned long long Value_141007290;
struct Element_141007290
{
    int nKey;                               // 0x00
    int nType;                              // 0x04
    int aRest[3];                           // 0x08
};
struct Layout_141007290
{
    void* p00;                              // 0x00
    Element_141007290* pElements;          // 0x08
    unsigned int nCount;                    // 0x10
};
struct Stream_141007290
{
    unsigned char* pData;                   // 0x00
    unsigned int n08;                       // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Shape_141007290
{
    char pad00[0x78];
    Element_141007290* pChannels;          // 0x78
    unsigned int nChannels;                 // 0x80
};
struct Model_141007290
{
    char pad00[0x10];
    void* pLoaded;                          // 0x10
    char pad18[0x20];
    Shape_141007290* pShape;               // 0x38
};
struct Buffer_141007290
{
    char pad00[0x38];
    Layout_141007290* pLayout;             // 0x38
    unsigned char* pStreams;                // 0x40
    unsigned int n48;                       // 0x48
    unsigned int nStreamSize;               // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nVertices;                 // 0x54
};
struct Mesh_141007290
{
    char pad00[0x98];
    Model_141007290* pModel;               // 0x98
    char padA0[0x10];
    Buffer_141007290* pBuffer;             // 0xB0
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Output_141007290
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
__forceinline unsigned int Find_141007290(const Layout_141007290* pLayout, int nKey)
{
    for (unsigned int i = 0; i < pLayout->nCount; ++i)
        if (nKey == pLayout->pElements[i].nKey)
            return i;
    return g_0000000141C48F60;
}
// A strided run of vertex data.
struct Span_141007290
{
    const unsigned char* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Span_141007290(const unsigned char* p, unsigned int nNumber, unsigned int nStep) : pData(p), nCount(nNumber), nStride(nStep) {}
    __forceinline bool IsValid() const { return pData && nCount; }
    __forceinline const Value_141007290& operator[](unsigned int i) const { return *(const Value_141007290*)(pData + nStride * i); }
};
__forceinline Span_141007290 GetSpan_141007290(const Buffer_141007290* pBuffer, unsigned int nElement)
{
    const Stream_141007290* pStream = (const Stream_141007290*)(pBuffer->pStreams + nElement * pBuffer->nStreamSize);
    unsigned int nStride = pStream->nStride;
    if (nStride >= 1 && nStride < sizeof(Value_141007290))
        return Span_141007290(nullptr, 0, 0);
    return Span_141007290(pStream->pData + pStream->nStride * pBuffer->nFirst, pBuffer->nVertices, pStream->nStride);
}
// Copies one vertex channel of a mesh into tOut; false when the mesh does not have it in this form.
// 0x0000000141007290
bool sub_0000000141007290(Output_141007290& tOut, unsigned int nChannel, const Mesh_141007290& tMesh, int nType)
{
    const Model_141007290* pModel = tMesh.pModel;
    if (!pModel || !pModel->pLoaded)
        return false;
    bool bCopied = false;
    if (const Buffer_141007290* pBuffer = tMesh.pBuffer)
    {
        const Shape_141007290* pShape = pModel->pShape;
        if (nChannel >= pShape->nChannels)
            return false;
        unsigned int nElement = Find_141007290(pBuffer->pLayout, pShape->pChannels[nChannel].nKey);
        if (nElement != (unsigned int)g_0000000141C48F60 && pBuffer->pLayout->pElements[nElement].nType == nType)
        {
            Span_141007290 tSpan = GetSpan_141007290(pBuffer, nElement);
            if (tSpan.IsValid())
            {
                for (unsigned int i = 0; i < tOut.nCount; ++i)
                    *(Value_141007290*)(tOut.pData + i * tOut.nStride) = tSpan[i];
                bCopied = true;
            }
        }
    }
    return bCopied;
}


