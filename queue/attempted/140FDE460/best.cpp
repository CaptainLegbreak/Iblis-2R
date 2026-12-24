// A view of a vertex stream: its data, element count and stride.
struct View_140FDE460
{
    const void* pData;                      // 0x00
    int nCount;                             // 0x08
    int nStride;                            // 0x0C

    View_140FDE460() {}
    View_140FDE460& operator=(const View_140FDE460& tOther)
    {
        pData = tOther.pData;
        nCount = tOther.nCount;
        nStride = tOther.nStride;
        return *this;
    }
};

struct Stream_140FDDC00
{
    View_140FDE460 GetView();   // 0x0000000140FDDC00
};

float sub_0000000140FDFD90(const View_140FDE460& tView, int nCount, int nStart, const unsigned short* pIndices);   // 0x0000000140FDFD90
float sub_0000000140FDFEE0(const View_140FDE460& tView, int nCount, int nStart, const unsigned short* pIndices);   // 0x0000000140FDFEE0
float sub_0000000140FE0030(const View_140FDE460& tView, int nCount, int nStart, const unsigned short* pIndices);   // 0x0000000140FE0030
float sub_0000000140FE0160(const View_140FDE460& tView, int nCount, int nStart, const unsigned short* pIndices);   // 0x0000000140FE0160

struct Mesh_140FDE460
{
    char pad00[0x10];
    Stream_140FDDC00 tStream;               // 0x10
    char pad11[0x44 - 0x11];
    int nVertices;                          // 0x44
    char pad48[0x08];
    const unsigned short* pIndices;         // 0x50
    int nIndices;                           // 0x58
    char pad5C[0x04];
    unsigned int nFlags;                    // 0x60: 1|2 list kinds, 4 strips
    char pad64[0x0C];
    float fArea;                            // 0x70: negative until worked out
    float fVolume;                          // 0x74: negative until worked out
};

// Works out the mesh's area and volume when they are still unknown (negative), from its vertices and indices.
// 0x0000000140FDE460
void sub_0000000140FDE460(Mesh_140FDE460* pMesh)
{
    if (!pMesh->nVertices)
        return;
    View_140FDE460 tView;
    tView = pMesh->tStream.GetView();
    int nSkip = (pMesh->nFlags & 3) ? 0 : 2;
    int nCount = pMesh->nIndices - nSkip;
    int nStart = 3 - nSkip;
    if (pMesh->fArea < 0.0f)
    {
        if (pMesh->nFlags & 4)
            pMesh->fArea = sub_0000000140FDFD90(tView, nCount, nStart, pMesh->pIndices);
        else
            pMesh->fArea = sub_0000000140FDFEE0(tView, nCount, nStart, pMesh->pIndices);
    }
    if (pMesh->fVolume < 0.0f)
    {
        if (pMesh->nFlags & 4)
            pMesh->fVolume = sub_0000000140FE0030(tView, nCount, nStart, pMesh->pIndices);
        else
            pMesh->fVolume = sub_0000000140FE0160(tView, nCount, nStart, pMesh->pIndices);
    }
}
