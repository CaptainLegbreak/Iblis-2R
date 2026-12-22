// Draws one part of a mesh: when the mesh is ready and the part index is in range, the clamped [lo, hi] range and
// the part's value go to the drawing call (0x141025660); when that is not possible, or the call refuses, the
// buffer is reset (0x1410230B0).
struct Buf1410230B0;
void sub_00000001410230B0(Buf1410230B0* pBuf);   // 0x00000001410230B0

struct Mesh_14101E570
{
    void* pVertices;                        // 0x00
    void* pIndices;                         // 0x08
    unsigned int* pParts;                   // 0x10
    unsigned int nParts;                    // 0x18
};

bool sub_0000000141025660(Buf1410230B0* pBuf, Mesh_14101E570* pMesh, void* p3, void* p4, int n5, int nLo, int nHi,
    int nDropped, unsigned int nPart, void* p10);   // 0x0000000141025660
// iblis: differs LTCG dropped the eighth parameter (build/ltcg_dropped_args.json); it is passed as 0 here

// 0x000000014101E570
void sub_000000014101E570(Buf1410230B0* pBuf, Mesh_14101E570* pMesh, void* p3, void* p4, int n5, int nFirst, int nSecond,
    unsigned int nIndex, void* p9)
{
    if (pMesh && pMesh->pVertices && pMesh->pIndices && nIndex < pMesh->nParts)
    {
        unsigned int nPart = pMesh->pParts[nIndex];
        int nLo = nSecond < nFirst ? nSecond : nFirst;
        nLo = nLo < 0 ? 0 : nLo;
        int nHi = nFirst > nSecond ? nFirst : nSecond;
        nHi = nHi < 0 ? 0 : nHi;
        if (sub_0000000141025660(pBuf, pMesh, p3, p4, n5, nLo, nHi, 0, nPart, p9))
            return;
    }
    sub_00000001410230B0(pBuf);
}
