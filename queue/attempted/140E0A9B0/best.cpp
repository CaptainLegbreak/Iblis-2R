// Updates the world transforms of a run of bones, last first: each bone's node combines its local transform with its
// parent's world matrix (identity for a root) into the bone's world matrix and is stamped with the update count;
// when the count wraps, every node's stamp is cleared first.
#include <xmmintrin.h>
struct Source_140E0A3F0;
void sub_0000000140E0A3F0(Source_140E0A3F0* pSource, void* pA, void* pB);   // 0x0000000140E0A3F0

struct Matrix_140E0A9B0
{
    float m[4][4];
};
struct alignas(16) AlignedMatrix_140E0A9B0 : Matrix_140E0A9B0
{
};
extern const AlignedMatrix_140E0A9B0 g_00000001416B7D60;   // 0x00000001416B7D60

struct Node_140E0A9B0
{
    void* pUnknown00;                       // 0x00
    char tSource[0x44];                     // 0x08
    unsigned int nStamp;                    // 0x4C
};

#pragma pack(push, 4)
struct Bone_140E0A9B0
{
    char unk0x00[8];
    int nParent;                            // 0x08
    char unk0x0C[0xA4 - 0x0C];
};
struct Skeleton_140E0A9B0
{
    char unk0x00[0xC];
    Bone_140E0A9B0* pBones;                 // 0x0C
};
struct Cache_140E0A9B0
{
    int nCount;                             // 0x00
    Node_140E0A9B0* pNodes;                 // 0x04
    char unk0x0C[4];
    unsigned int nStamp;                    // 0x10
};
struct Pose_140E0A9B0
{
    char unk0x00[4];
    Matrix_140E0A9B0* pWorld;               // 0x04
};
#pragma pack(pop)

// 0x0000000140E0A9B0
void sub_0000000140E0A9B0(const Skeleton_140E0A9B0* pSkeleton, int nFirst, int nLast, const int* pBones, Cache_140E0A9B0* pCache, void* pUnused, Pose_140E0A9B0* pPose)
{
    if (nFirst < 0 || nFirst > nLast)
        return;
    if (++pCache->nStamp == 0)
    {
        pCache->nStamp = 1;
        for (int i = 0; i < pCache->nCount; ++i)
            pCache->pNodes[i].nStamp = 0;
    }
    unsigned int nStamp = pCache->nStamp;
    Matrix_140E0A9B0* pWorld = pPose->pWorld;
    Node_140E0A9B0* pNodes = pCache->pNodes;
    const Matrix_140E0A9B0* pIdentity = &g_00000001416B7D60;
    Matrix_140E0A9B0 tIdentity;
    if ((unsigned long long)pIdentity & 0xF)
    {
        for (int r = 0; r < 4; ++r)
            _mm_storeu_ps(tIdentity.m[r], _mm_load_ps(g_00000001416B7D60.m[r]));
        pIdentity = &tIdentity;
    }
    for (long long i = nFirst; i >= 0; --i)
    {
        int nBone = pBones[i];
        Node_140E0A9B0& tNode = pNodes[nBone];
        Matrix_140E0A9B0* pOut = &pWorld[nBone];
        int nParent = pSkeleton->pBones[nBone].nParent;
        const Matrix_140E0A9B0* pParent = nParent == -1 ? pIdentity : &pWorld[nParent];
        sub_0000000140E0A3F0((Source_140E0A3F0*)tNode.tSource, (void*)pParent, pOut);
        tNode.nStamp = nStamp;
    }
}
