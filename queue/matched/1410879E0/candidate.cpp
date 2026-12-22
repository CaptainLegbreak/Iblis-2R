extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct Element_1410879E0
{
    int nKey;                               // 0x00
    int nType;                              // 0x04
    int aRest[3];                           // 0x08
};
struct Layout_1410879E0
{
    void* p00;                              // 0x00
    Element_1410879E0* pElements;          // 0x08
    unsigned int nCount;                    // 0x10
};
struct Stream_1410879E0
{
    unsigned char* pData;                   // 0x00
    unsigned int n08;                       // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Shape_1410879E0
{
    char pad00[0x78];
    Element_1410879E0* pChannels;          // 0x78
    unsigned int nChannels;                 // 0x80
};
struct Model_1410879E0
{
    char pad00[0x10];
    void* pLoaded;                          // 0x10
    char pad18[0x20];
    Shape_1410879E0* pShape;               // 0x38
};
struct Buffer_1410879E0
{
    char pad00[0x38];
    Layout_1410879E0* pLayout;             // 0x38
    unsigned char* pStreams;                // 0x40
    unsigned int n48;                       // 0x48
    unsigned int nStreamSize;               // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nVertices;                 // 0x54
};
struct Mesh_1410879E0
{
    char pad00[0x98];
    Model_1410879E0* pModel;               // 0x98
    char padA0[0x10];
    Buffer_1410879E0* pBuffer;             // 0xB0
};
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Output_1410879E0
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline void Clear()
    {
        if (pData && nCount)
        {
            if (nStride != 4)
            {
                for (unsigned int i = 0; i < nCount; ++i)
                    *(int*)(pData + i * nStride) = 0;
            }
            else
                memset(pData, 0, nCount * 4);
        }
    }
};
__forceinline unsigned int Find_1410879E0(const Layout_1410879E0* pLayout, int nKey)
{
    for (unsigned int i = 0; i < pLayout->nCount; ++i)
        if (nKey == pLayout->pElements[i].nKey)
            return i;
    return g_0000000141D38140;
}
// A strided run of vertex data.
struct Span_1410879E0
{
    const unsigned char* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline Span_1410879E0(const unsigned char* p, unsigned int nNumber, unsigned int nStep) : pData(p), nCount(nNumber), nStride(nStep) {}
    __forceinline bool IsValid() const { return pData && nCount; }
    __forceinline const int& operator[](unsigned int i) const { return *(const int*)(pData + nStride * i); }
};
__forceinline Span_1410879E0 GetSpan_1410879E0(const Buffer_1410879E0* pBuffer, unsigned int nElement)
{
    const Stream_1410879E0* pStream = (const Stream_1410879E0*)(pBuffer->pStreams + nElement * pBuffer->nStreamSize);
    unsigned int nStride = pStream->nStride;
    if (nStride >= 1 && nStride < 4)
        return Span_1410879E0(nullptr, 0, 0);
    return Span_1410879E0(pStream->pData + pStream->nStride * pBuffer->nFirst, pBuffer->nVertices, pStream->nStride);
}
__forceinline bool Copy_1410879E0(Output_1410879E0& tOut, unsigned int nChannel, const Mesh_1410879E0& tMesh)
{
    const Model_1410879E0* pModel = tMesh.pModel;
    if (!pModel || !pModel->pLoaded)
        return false;
    bool bCopied = false;
    if (const Buffer_1410879E0* pBuffer = tMesh.pBuffer)
    {
        const Shape_1410879E0* pShape = pModel->pShape;
        if (nChannel >= pShape->nChannels)
            return false;
        const Layout_1410879E0* pLayout = pBuffer->pLayout;
        unsigned int nElement = Find_1410879E0(pLayout, pShape->pChannels[nChannel].nKey);
        if (nElement != (unsigned int)g_0000000141D38140 && pLayout->pElements[nElement].nType == 0x19)
        {
            Span_1410879E0 tSpan = GetSpan_1410879E0(pBuffer, nElement);
            if (tSpan.IsValid())
            {
                for (unsigned int i = 0; i < tOut.nCount; ++i)
                    *(int*)(tOut.pData + i * tOut.nStride) = tSpan[i];
                bCopied = true;
            }
        }
    }
    return bCopied;
}

// Copies one vertex channel of a mesh into tOut, or clears tOut when the mesh does not have it in this form.
// 0x00000001410879E0
void sub_00000001410879E0(Output_1410879E0& tOut, unsigned int nChannel, const Mesh_1410879E0& tMesh)
{
    if (!Copy_1410879E0(tOut, nChannel, tMesh))
        tOut.Clear();
}
