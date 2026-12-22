struct Value_14108B6C0 { float x, y, z; };
struct Element_14108B6C0
{
    int nKey;                               // 0x00
    int nType;                              // 0x04
    int aRest[3];                           // 0x08
};
struct Layout_14108B6C0
{
    void* p00;                              // 0x00
    Element_14108B6C0* pElements;          // 0x08
    unsigned int nCount;                    // 0x10
};
struct Stream_14108B6C0
{
    unsigned char* pData;                   // 0x00
    unsigned int n08;                       // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Shape_14108B6C0
{
    char pad00[0x78];
    Element_14108B6C0* pChannels;          // 0x78
    unsigned int nChannels;                 // 0x80
};
struct Model_14108B6C0
{
    char pad00[0x10];
    void* pLoaded;                          // 0x10
    char pad18[0x20];
    Shape_14108B6C0* pShape;               // 0x38
};
struct Buffer_14108B6C0
{
    char pad00[0x38];
    Layout_14108B6C0* pLayout;             // 0x38
    unsigned char* pStreams;                // 0x40
    unsigned int n48;                       // 0x48
    unsigned int nStreamSize;               // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nVertices;                 // 0x54
};
struct Mesh_14108B6C0
{
    char pad00[0x98];
    Model_14108B6C0* pModel;               // 0x98
    char padA0[0x10];
    Buffer_14108B6C0* pBuffer;             // 0xB0
};
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Output_14108B6C0
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
__forceinline unsigned int Find_14108B6C0(const Layout_14108B6C0* pLayout, int nKey)
{
    for (unsigned int i = 0; i < pLayout->nCount; ++i)
        if (nKey == pLayout->pElements[i].nKey)
            return i;
    return g_0000000141D38140;
}
// A strided run of vertex data.
struct Span_14108B6C0
{
    const unsigned char* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Span_14108B6C0(const unsigned char* p, unsigned int nNumber, unsigned int nStep) : pData(p), nCount(nNumber), nStride(nStep) {}
    __forceinline bool IsValid() const { return pData && nCount; }
    __forceinline const Value_14108B6C0& operator[](unsigned int i) const { return *(const Value_14108B6C0*)(pData + nStride * i); }
};
__forceinline Span_14108B6C0 GetSpan_14108B6C0(const Buffer_14108B6C0* pBuffer, unsigned int nElement)
{
    const Stream_14108B6C0* pStream = (const Stream_14108B6C0*)(pBuffer->pStreams + nElement * pBuffer->nStreamSize);
    unsigned int nStride = pStream->nStride;
    if (nStride >= 1 && nStride < sizeof(Value_14108B6C0))
        return Span_14108B6C0(nullptr, 0, 0);
    return Span_14108B6C0(pStream->pData + pStream->nStride * pBuffer->nFirst, pBuffer->nVertices, pStream->nStride);
}
// Copies one vertex channel of a mesh into tOut; false when the mesh does not have it in this form.
// 0x000000014108B6C0
bool sub_000000014108B6C0(Output_14108B6C0& tOut, unsigned int nChannel, const Mesh_14108B6C0& tMesh, int nType)
{
    const Model_14108B6C0* pModel = tMesh.pModel;
    if (!pModel || !pModel->pLoaded)
        return false;
    bool bCopied = false;
    if (const Buffer_14108B6C0* pBuffer = tMesh.pBuffer)
    {
        const Shape_14108B6C0* pShape = pModel->pShape;
        if (nChannel >= pShape->nChannels)
            return false;
        unsigned int nElement = Find_14108B6C0(pBuffer->pLayout, pShape->pChannels[nChannel].nKey);
        if (nElement != (unsigned int)g_0000000141D38140 && pBuffer->pLayout->pElements[nElement].nType == nType)
        {
            Span_14108B6C0 tSpan = GetSpan_14108B6C0(pBuffer, nElement);
            if (tSpan.IsValid())
            {
                for (unsigned int i = 0; i < tOut.nCount; ++i)
                    { const Value_14108B6C0 tValue = tSpan[i]; *(Value_14108B6C0*)(tOut.pData + i * tOut.nStride) = tValue; }
                bCopied = true;
            }
        }
    }
    return bCopied;
}


