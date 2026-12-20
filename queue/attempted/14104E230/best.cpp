struct Vector3
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08
};
Vector3 sub_0000000140943F50(const Vector3& a, const Vector3& b);   // 0x0000000140943F50
Vector3 sub_0000000140943F90(const Vector3& a, const Vector3& b);   // 0x0000000140943F90

struct Mesh_14104E230
{
    char pad00[0x10];
    char tHeader[8];          // 0x10
    void* pVertices;          // 0x18
    unsigned int nVertices;   // 0x20
    char pad24[4];
    void* pIndices;           // 0x28
    unsigned int nIndices;    // 0x30
    char pad34[4];
    void* pAdjacency;         // 0x38
    unsigned int nAdjacency;  // 0x40
    char pad44[4];
    Vector3 vMin;             // 0x48
    char pad54[4];
    Vector3 vMax;             // 0x58
};

struct MeshView_14104E230
{
    void* pHeader;            // 0x00
    unsigned int nCount;      // 0x08
    char pad0C[4];
    void* pVertices;          // 0x10
    void* pIndices;           // 0x18
    void* pAdjacency;         // 0x20
    Vector3 vMin;             // 0x28
    Vector3 vMax;             // 0x34
};

// Fills a view of the mesh: its buffers, bounds and the face count the index and adjacency buffers can hold.
// 0x000000014104E230
void sub_000000014104E230(Mesh_14104E230* pMesh, MeshView_14104E230* pView)
{
    pView->nCount = pMesh->nVertices;
    pView->pVertices = pMesh->pVertices;
    pView->pIndices = pMesh->pIndices;
    pView->pAdjacency = pMesh->pAdjacency;
    pView->vMin = sub_0000000140943F50(pMesh->vMin, pMesh->vMax);
    pView->vMax = sub_0000000140943F90(pMesh->vMax, pMesh->vMin);
    pView->pHeader = pMesh->tHeader;
    unsigned int nCount = pMesh->nVertices;
    if (pMesh->nIndices != nCount * 3)
    {
        nCount = pMesh->nIndices / 3 < nCount ? pMesh->nIndices / 3 : nCount;
        pView->nCount = nCount;
    }
    if (pMesh->pAdjacency && pMesh->nAdjacency != nCount * 6)
    {
        if (pMesh->nAdjacency)
            pView->nCount = pMesh->nAdjacency / 6 < nCount ? pMesh->nAdjacency / 6 : nCount;
        else
            pView->pAdjacency = nullptr;
    }
}
