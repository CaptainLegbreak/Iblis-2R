// Accessor shape read from the disassembly.


extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
struct Vector3_141003C30
{
    float x;
    float y;
    float z;
};

struct Span_140F88E50
{
    char* pData;
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
void sub_0000000140F88E50(Span_140F88E50* pSpan);   // 0x0000000140F88E50

extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Attribute_141003C30
{
    unsigned int nKey;                      // 0x00
    int nType;                              // 0x04
    char aUnk08[0x14 - 0x08];
};
struct Layout_141003C30
{
    char aUnk00[0x08];
    Attribute_141003C30* pAttributes;       // 0x08
    unsigned int nAttributes;               // 0x10
};
struct Stream_141003C30
{
    char* pData;                            // 0x00
    char aUnk08[0x0C - 0x08];
    unsigned int nStride;                   // 0x0C
};
struct Vertices_141003C30
{
    char aUnk00[0x38];
    Layout_141003C30* pLayout;              // 0x38
    char* pStreams;                         // 0x40
    char aUnk48[0x4C - 0x48];
    unsigned int nStreamStride;             // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nVertices;                 // 0x54
};
struct Semantics_141003C30
{
    char aUnk00[0x78];
    Attribute_141003C30* pAttributes;       // 0x78
    unsigned int nAttributes;               // 0x80
};
struct Geometry_141003C30
{
    char aUnk00[0x10];
    void* pData;                            // 0x10
    char aUnk18[0x38 - 0x18];
    Semantics_141003C30* pSemantics;        // 0x38
};
struct Mesh_141003C30
{
    char aUnk00[0x98];
    Geometry_141003C30* pGeometry;          // 0x98
    char aUnkA0[0xB0 - 0xA0];
    Vertices_141003C30* pVertices;          // 0xB0
};

inline unsigned int FindAttribute_141003C30(Layout_141003C30* pLayout, unsigned int nKey)
{
    for (unsigned int i = 0; i < pLayout->nAttributes; ++i)
    {
        if (nKey == pLayout->pAttributes[i].nKey)
            return i;
    }
    return g_0000000141C48F60;
}

// Copies the mesh's 12-byte attribute nIndex (type 0x21) into the strided output; when the mesh has no such
// attribute, or its stream is unusable, the output is cleared.
// 0x0000000141003C30
void sub_0000000141003C30(Span_140F88E50* pOut, unsigned int nIndex, Mesh_141003C30* pMesh)
{
    Geometry_141003C30* pGeometry = pMesh->pGeometry;
    if (pGeometry && pGeometry->pData)
    {
        Vertices_141003C30* pVertices = pMesh->pVertices;
        if (pVertices && nIndex < pGeometry->pSemantics->nAttributes)
        {
            Layout_141003C30* pLayout = pVertices->pLayout;
            unsigned int nAttribute = FindAttribute_141003C30(pLayout, pGeometry->pSemantics->pAttributes[nIndex].nKey);
            if (nAttribute != g_0000000141C48F60 && pLayout->pAttributes[nAttribute].nType == 0x21)
            {
                Stream_141003C30* pStream = (Stream_141003C30*)(pVertices->pStreams + nAttribute * pVertices->nStreamStride);
                unsigned int nStride = LoadB(pStream->nStride);
                if (!nStride || nStride >= sizeof(Vector3_141003C30))
                {
                    char* pSource = pStream->pData + nStride * pVertices->nFirst;
                    if (pSource && pVertices->nVertices)
                    {
                        for (unsigned int i = 0; i < pOut->nCount; ++i)
                        {
                            unsigned int nOutOffset = i * pOut->nStride;
                            unsigned int nInOffset = nStride * i;
                            Vector3_141003C30 tValue = *(Vector3_141003C30*)(pSource + nInOffset);
                            *(Vector3_141003C30*)(pOut->pData + nOutOffset) = tValue;
                        }
                        return;
                    }
                }
            }
        }
    }
    sub_0000000140F88E50(pOut);
}
