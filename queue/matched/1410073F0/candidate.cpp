struct Value_1410073F0 { float x, y, z; };
struct Element_1410073F0
{
    int nKey;                               // 0x00
    int nType;                              // 0x04
    int aRest[3];                           // 0x08
};
struct Layout_1410073F0
{
    void* p00;                              // 0x00
    Element_1410073F0* pElements;          // 0x08
    unsigned int nCount;                    // 0x10
};
struct Stream_1410073F0
{
    unsigned char* pData;                   // 0x00
    unsigned int n08;                       // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Shape_1410073F0
{
    char pad00[0x78];
    Element_1410073F0* pChannels;          // 0x78
    unsigned int nChannels;                 // 0x80
};
struct Model_1410073F0
{
    char pad00[0x10];
    void* pLoaded;                          // 0x10
    char pad18[0x20];
    Shape_1410073F0* pShape;               // 0x38
};
struct Buffer_1410073F0
{
    char pad00[0x38];
    Layout_1410073F0* pLayout;             // 0x38
    unsigned char* pStreams;                // 0x40
    unsigned int n48;                       // 0x48
    unsigned int nStreamSize;               // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nVertices;                 // 0x54
};
struct Mesh_1410073F0
{
    char pad00[0x98];
    Model_1410073F0* pModel;               // 0x98
    char padA0[0x10];
    Buffer_1410073F0* pBuffer;             // 0xB0
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Output_1410073F0
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
__forceinline unsigned int Find_1410073F0(const Layout_1410073F0* pLayout, int nKey)
{
    for (unsigned int i = 0; i < pLayout->nCount; ++i)
        if (nKey == pLayout->pElements[i].nKey)
            return i;
    return g_0000000141C48F60;
}
// A strided run of vertex data.
struct Span_1410073F0
{
    const unsigned char* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Span_1410073F0(const unsigned char* p, unsigned int nNumber, unsigned int nStep) : pData(p), nCount(nNumber), nStride(nStep) {}
    __forceinline bool IsValid() const { return pData && nCount; }
    __forceinline const Value_1410073F0& operator[](unsigned int i) const { return *(const Value_1410073F0*)(pData + nStride * i); }
};
__forceinline Span_1410073F0 GetSpan_1410073F0(const Buffer_1410073F0* pBuffer, unsigned int nElement)
{
    const Stream_1410073F0* pStream = (const Stream_1410073F0*)(pBuffer->pStreams + nElement * pBuffer->nStreamSize);
    unsigned int nStride = pStream->nStride;
    if (nStride >= 1 && nStride < sizeof(Value_1410073F0))
        return Span_1410073F0(nullptr, 0, 0);
    return Span_1410073F0(pStream->pData + pStream->nStride * pBuffer->nFirst, pBuffer->nVertices, pStream->nStride);
}
// Copies one vertex channel of a mesh into tOut; false when the mesh does not have it in this form.
// 0x00000001410073F0
bool sub_00000001410073F0(Output_1410073F0& tOut, unsigned int nChannel, const Mesh_1410073F0& tMesh, int nType)
{
    const Model_1410073F0* pModel = tMesh.pModel;
    if (!pModel || !pModel->pLoaded)
        return false;
    bool bCopied = false;
    if (const Buffer_1410073F0* pBuffer = tMesh.pBuffer)
    {
        const Shape_1410073F0* pShape = pModel->pShape;
        if (nChannel >= pShape->nChannels)
            return false;
        unsigned int nElement = Find_1410073F0(pBuffer->pLayout, pShape->pChannels[nChannel].nKey);
        if (nElement != (unsigned int)g_0000000141C48F60 && pBuffer->pLayout->pElements[nElement].nType == nType)
        {
            Span_1410073F0 tSpan = GetSpan_1410073F0(pBuffer, nElement);
            if (tSpan.IsValid())
            {
                for (unsigned int i = 0; i < tOut.nCount; ++i)
                    { const Value_1410073F0 tValue = tSpan[i]; *(Value_1410073F0*)(tOut.pData + i * tOut.nStride) = tValue; }
                bCopied = true;
            }
        }
    }
    return bCopied;
}


