// Re-orders a mesh's axes: the bounds' components are permuted (perm[i] picks the source component) and scaled
// (max also offset), and every triangle's three vertex indices are permuted the same way.
struct Mesh_140E1A870
{
    char pad00[0x04];
    float aMin[3];                          // 0x04
    float aMax[3];                          // 0x10
    int nIndices;                           // 0x1C
    unsigned short* pIndices;               // 0x20
};

struct Owner_140E1A870
{
    void* pVtbl;                            // 0x00
    Mesh_140E1A870* pMesh;                  // 0x08
};

struct Row_140E1A870
{
    float aValues[4];
};

struct Perm_140E1A870
{
    int aValues[4];
};

// 0x0000000140E1A870
void sub_0000000140E1A870(Owner_140E1A870* pThis, void* pUnused, const Row_140E1A870* pScale, const Row_140E1A870* pOffset,
    const Perm_140E1A870* pPerm)
{
    Mesh_140E1A870* pMesh = pThis->pMesh;
    int nTriangles = pMesh->nIndices / 4;
    float aMin[4][4];
    float aMax[4][4];
    for (int i = 0; i < 3; ++i)
    {
        aMin[i][0] = pMesh->aMin[i];
        aMax[i][0] = pMesh->aMax[i];
    }
    for (int i = 0; i < 3; ++i)
    {
        int k = pPerm[i].aValues[0];
        pMesh->aMin[i] = (&aMin[0][0])[k] * pScale[i].aValues[0];
        pMesh->aMax[i] = (&aMax[0][0])[k] * pScale[i].aValues[0] + pOffset[i].aValues[0];
    }
    unsigned short* pIndex = pMesh->pIndices + nTriangles;
    for (int n = 0; n < nTriangles; ++n, pIndex += 3)
    {
        unsigned short aOld[4][4];
        aOld[0][0] = pIndex[0];
        aOld[1][0] = pIndex[1];
        aOld[2][0] = pIndex[2];
        pIndex[0] = (&aOld[0][0])[pPerm[0].aValues[0]];
        pIndex[1] = (&aOld[0][0])[pPerm[1].aValues[0]];
        pIndex[2] = (&aOld[0][0])[pPerm[2].aValues[0]];
    }
}
