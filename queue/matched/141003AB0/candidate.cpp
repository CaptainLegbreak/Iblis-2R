extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct Element_141003AB0
{
    int nKey;                               // 0x00
    int nType;                              // 0x04
    int aRest[3];                           // 0x08
};
struct Layout_141003AB0
{
    void* p00;                              // 0x00
    Element_141003AB0* pElements;          // 0x08
    unsigned int nCount;                    // 0x10
};
struct Stream_141003AB0
{
    unsigned char* pData;                   // 0x00
    unsigned int n08;                       // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Shape_141003AB0
{
    char pad00[0x78];
    Element_141003AB0* pChannels;          // 0x78
    unsigned int nChannels;                 // 0x80
};
struct Model_141003AB0
{
    char pad00[0x10];
    void* pLoaded;                          // 0x10
    char pad18[0x20];
    Shape_141003AB0* pShape;               // 0x38
};
struct Buffer_141003AB0
{
    char pad00[0x38];
    Layout_141003AB0* pLayout;             // 0x38
    unsigned char* pStreams;                // 0x40
    unsigned int n48;                       // 0x48
    unsigned int nStreamSize;               // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nVertices;                 // 0x54
};
struct Mesh_141003AB0
{
    char pad00[0x98];
    Model_141003AB0* pModel;               // 0x98
    char padA0[0x10];
    Buffer_141003AB0* pBuffer;             // 0xB0
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Value_141003AB0
{
    float a, b;
};

struct Output_141003AB0
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline void Clear()
    {
        if (pData && nCount)
        {
            if (nStride != 8)
            {
                for (unsigned int i = 0; i < nCount; ++i)
                    *(unsigned long long*)(pData + i * nStride) = 0;
            }
            else
                memset(pData, 0, nCount * 8);
        }
    }
};
__forceinline unsigned int Find_141003AB0(const Layout_141003AB0* pLayout, int nKey)
{
    for (unsigned int i = 0; i < pLayout->nCount; ++i)
        if (nKey == pLayout->pElements[i].nKey)
            return i;
    return g_0000000141C48F60;
}
// A strided run of vertex data.
struct Span_141003AB0
{
    const unsigned char* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Span_141003AB0(const unsigned char* p, unsigned int nNumber, unsigned int nStep) : pData(p), nCount(nNumber), nStride(nStep) {}
    __forceinline bool IsValid() const { return pData && nCount; }
    __forceinline const Value_141003AB0& operator[](unsigned int i) const { return *(const Value_141003AB0*)(pData + nStride * i); }
};
__forceinline Span_141003AB0 GetSpan_141003AB0(const Buffer_141003AB0* pBuffer, unsigned int nElement)
{
    const Stream_141003AB0* pStream = (const Stream_141003AB0*)(pBuffer->pStreams + nElement * pBuffer->nStreamSize);
    unsigned int nStride = pStream->nStride;
    if (nStride >= 1 && nStride < 8)
        return Span_141003AB0(nullptr, 0, 0);
    return Span_141003AB0(pStream->pData + pStream->nStride * pBuffer->nFirst, pBuffer->nVertices, pStream->nStride);
}
__forceinline bool Copy_141003AB0(Output_141003AB0& tOut, unsigned int nChannel, const Mesh_141003AB0& tMesh)
{
    const Model_141003AB0* pModel = tMesh.pModel;
    if (!pModel || !pModel->pLoaded)
        return false;
    bool bCopied = false;
    if (const Buffer_141003AB0* pBuffer = tMesh.pBuffer)
    {
        const Shape_141003AB0* pShape = pModel->pShape;
        if (nChannel >= pShape->nChannels)
            return false;
        const Layout_141003AB0* const& pLayout = pBuffer->pLayout;
        unsigned int nElement = Find_141003AB0(pLayout, pShape->pChannels[nChannel].nKey);
        if (nElement != (unsigned int)g_0000000141C48F60 && pLayout->pElements[nElement].nType == 0x20)
        {
            Span_141003AB0 tSpan = GetSpan_141003AB0(pBuffer, nElement);
            if (tSpan.IsValid())
            {
                for (unsigned int i = 0; i < tOut.nCount; ++i)
                {
                    Value_141003AB0 v = tSpan[i];
                    *(Value_141003AB0*)(tOut.pData + i * tOut.nStride) = v;
                }
                bCopied = true;
            }
        }
    }
    return bCopied;
}

// Copies one vertex channel of a mesh into tOut, or clears tOut when the mesh does not have it in this form.
// 0x0000000141003AB0
void sub_0000000141003AB0(Output_141003AB0& tOut, unsigned int nChannel, const Mesh_141003AB0& tMesh)
{
    if (!Copy_141003AB0(tOut, nChannel, tMesh))
        tOut.Clear();
}
