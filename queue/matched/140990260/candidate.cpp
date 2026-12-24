struct Context_140990260;

// One of the two vertex/triangle lists (0x30 bytes).
struct Mesh_140990260
{
    char aData[0x30];
};

struct Builder_140990260
{
    Context_140990260* pContext;        // 0x00
    int nError;                         // 0x08
    int nPad0C;                         // 0x0C
    int nMode;                          // 0x10
    int nPad14;                         // 0x14
    Mesh_140990260 aMeshes[2];          // 0x18
};

struct Point_140990260
{
    int nX;                             // 16.16 fixed point
    int nY;
};

int sub_000000014098FDE0(Mesh_140990260* pMesh, int nX, int nY, Context_140990260* pContext, int* pIndex);   // 0x000000014098FDE0
int sub_000000014098FF30(Mesh_140990260* pMesh, int nFirst, int nSecond, int nThird, Context_140990260* pContext);   // 0x000000014098FF30

static __forceinline int Round_140990260(int nValue)
{
    return (nValue - (int)((unsigned int)nValue >> 31) + 0x8000) >> 16;
}

// Adds a triangle from three fixed-point points to mesh 0 or 1 (the index is capped at 1): adds each vertex,
// then the triangle; the first error is kept, and mode other than 1 is error 6.
// 0x0000000140990260
void sub_0000000140990260(Builder_140990260* pBuilder, unsigned int nMesh, const Point_140990260* pPoints)
{
    if (pBuilder->nError)
        return;
    unsigned int nIndex = nMesh <= 1 ? nMesh : 1;
    Context_140990260* pContext = pBuilder->pContext;
    Mesh_140990260* pMesh = &pBuilder->aMeshes[nIndex];
    int nError;
    if (pBuilder->nMode == 1)
    {
        int aIndices[3];
        for (int i = 0; i < 3; ++i, ++pPoints)
        {
            nError = sub_000000014098FDE0(pMesh, Round_140990260(pPoints->nX), Round_140990260(pPoints->nY), pContext, &aIndices[i]);
            if (nError)
                goto fail;
        }
        nError = sub_000000014098FF30(pMesh, aIndices[0], aIndices[1], aIndices[2], pContext);
        if (!nError)
            return;
    }
    else
    {
        nError = 6;
    }
fail:
    pBuilder->nError = nError;
}
