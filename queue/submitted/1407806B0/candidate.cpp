// Fills a face description from the mesh: the three corner positions scaled by the mesh scale, up to three optional
// extra corners (a missing one repeats an earlier corner and is flagged absent), the raw vertex indices, the face
// number and the face's three 16-bit attributes.
#include <xmmintrin.h>

struct Face_00000001407806B0
{
    int aVertices[6];                   // 0x00  entries 3-5 are -1 when absent
    unsigned short aAttributes[3];      // 0x18
    unsigned short nPad1E;
};

struct FaceInfo_00000001407806B0
{
    float aCorners[6][4];               // 0x00
    int aVertices[6];                   // 0x60
    bool abHasCorner[3];                // 0x78  corners 3-5
    int nFace;                          // 0x7C
    unsigned short aAttributes[3];      // 0x80
};

struct Mesh_00000001407806B0
{
    __m128 vScale;                      // 0x00
    char pad10[0x18];
    float (*pPositions)[4];             // 0x28
    Face_00000001407806B0* pFaces;      // 0x30

    void sub_00000001407806B0(FaceInfo_00000001407806B0* pInfo, int nFace);
};

// 0x00000001407806B0
void Mesh_00000001407806B0::sub_00000001407806B0(FaceInfo_00000001407806B0* pInfo, int nFace)
{
    const Face_00000001407806B0* pFace = &pFaces[nFace];
    __m128 v0 = _mm_mul_ps(_mm_loadu_ps(pPositions[pFace->aVertices[0]]), vScale);
    _mm_storeu_ps(pInfo->aCorners[0], v0);
    __m128 v1 = _mm_mul_ps(_mm_loadu_ps(pPositions[pFace->aVertices[1]]), vScale);
    _mm_storeu_ps(pInfo->aCorners[1], v1);
    __m128 v2 = _mm_mul_ps(_mm_loadu_ps(pPositions[pFace->aVertices[2]]), vScale);
    _mm_storeu_ps(pInfo->aCorners[2], v2);

    __m128 v3;
    bool bHas3;
    if (pFace->aVertices[3] != -1)
    {
        v3 = _mm_mul_ps(_mm_loadu_ps(pPositions[pFace->aVertices[3]]), vScale);
        bHas3 = true;
    }
    else
    {
        v3 = v2;
        bHas3 = false;
    }
    _mm_storeu_ps(pInfo->aCorners[3], v3);
    pInfo->abHasCorner[0] = bHas3;

    if (pFace->aVertices[4] != -1)
    {
        _mm_storeu_ps(pInfo->aCorners[4], _mm_mul_ps(_mm_loadu_ps(pPositions[pFace->aVertices[4]]), vScale));
        pInfo->abHasCorner[1] = true;
    }
    else
    {
        _mm_storeu_ps(pInfo->aCorners[4], v0);
        pInfo->abHasCorner[1] = false;
    }

    if (pFace->aVertices[5] != -1)
    {
        _mm_storeu_ps(pInfo->aCorners[5], _mm_mul_ps(_mm_loadu_ps(pPositions[pFace->aVertices[5]]), vScale));
        pInfo->abHasCorner[2] = true;
    }
    else
    {
        _mm_storeu_ps(pInfo->aCorners[5], v1);
        pInfo->abHasCorner[2] = false;
    }

    for (int i = 0; i < 6; ++i)
        pInfo->aVertices[i] = pFace->aVertices[i];
    pInfo->nFace = nFace;
    for (int i = 0; i < 3; ++i)
        pInfo->aAttributes[i] = pFace->aAttributes[i];
}
