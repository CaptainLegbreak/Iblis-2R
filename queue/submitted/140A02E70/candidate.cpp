struct Context_140A02E70;

// One of the two vertex/triangle lists (0x30 bytes).
struct Mesh_140A02E70
{
    char aData[0x30];
};

struct Builder_140A02E70
{
    Context_140A02E70* pContext;        // 0x00
    int nError;                         // 0x08
    int nPad0C;                         // 0x0C
    int nMode;                          // 0x10
    int nPad14;                         // 0x14
    Mesh_140A02E70 aMeshes[2];          // 0x18
};

struct Point_140A02E70
{
    int nX;                             // 16.16 fixed point
    int nY;
};

int sub_0000000140A029F0(Mesh_140A02E70* pMesh, int nX, int nY, Context_140A02E70* pContext, int* pIndex);   // 0x0000000140A029F0
int sub_0000000140A02B40(Mesh_140A02E70* pMesh, int nFirst, int nSecond, int nThird, Context_140A02E70* pContext);   // 0x0000000140A02B40

static __forceinline int Round_140A02E70(int nValue)
{
    return (nValue - (int)((unsigned int)nValue >> 31) + 0x8000) >> 16;
}

// Adds a triangle from three fixed-point points to mesh 0 or 1 (the index is capped at 1): adds each vertex,
// then the triangle; the first error is kept, and mode other than 1 is error 6.
// 0x0000000140A02E70
void sub_0000000140A02E70(Builder_140A02E70* pBuilder, unsigned int nMesh, const Point_140A02E70* pPoints)
{
    if (pBuilder->nError)
        return;
    unsigned int nIndex = nMesh <= 1 ? nMesh : 1;
    Context_140A02E70* pContext = pBuilder->pContext;
    Mesh_140A02E70* pMesh = &pBuilder->aMeshes[nIndex];
    int nError;
    if (pBuilder->nMode == 1)
    {
        int aIndices[3];
        for (int i = 0; i < 3; ++i, ++pPoints)
        {
            nError = sub_0000000140A029F0(pMesh, Round_140A02E70(pPoints->nX), Round_140A02E70(pPoints->nY), pContext, &aIndices[i]);
            if (nError)
                goto fail;
        }
        nError = sub_0000000140A02B40(pMesh, aIndices[0], aIndices[1], aIndices[2], pContext);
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
