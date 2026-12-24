extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
struct Source_140D86120;
void sub_0000000140D86120(Source_140D86120* pSource, void* pA, void* pB);   // 0x0000000140D86120

struct Matrix_140D864B0
{
    float m[16];
};

extern __declspec(align(16)) const Matrix_140D864B0 g_00000001415CFDE0;   // 0x00000001415CFDE0

// A bone: its parent's index (-1 for a root) and its local transform.
struct Bone_140D864B0
{
    char aUnk00[8];
    int nParent;                            // 0x08
    char tLocal[0x98];                      // 0x0C
};

// A pose entry: a local transform that overrides the bone's.
struct PoseEntry_140D864B0
{
    char aUnk00[8];
    char tLocal[0x48];                      // 0x08
};

#pragma pack(push, 4)
struct Bones_140D864B0
{
    char aUnk00[8];
    int nCount;                             // 0x08
    Bone_140D864B0* pBones;                 // 0x0C
};

struct Pose_140D864B0
{
    int nCount;                             // 0x00
    PoseEntry_140D864B0* pEntries;          // 0x04
};

struct Matrices_140D864B0
{
    int nCount;                             // 0x00
    Matrix_140D864B0* pMatrices;            // 0x04
};
#pragma pack(pop)

// Builds the first nBones world matrices: each from its parent's (or the identity for a root) and its local
// transform, taken from the pose for the first nPosed bones and from the skeleton after that.
// 0x0000000140D864B0
void sub_0000000140D864B0(const Bones_140D864B0* pSkeleton, void* pUnused, int nBones, void* pUnused2, int nPosed, const Pose_140D864B0* pPose, void* pUnused3, Matrices_140D864B0* pWorld)
{
    if (nBones < 0)
        return;
    if (nPosed < 0 || nPosed > pPose->nCount || nBones > pSkeleton->nCount || nBones > pWorld->nCount)
        return;
    const Matrix_140D864B0* pIdentity = &g_00000001415CFDE0;
    __declspec(align(8)) Matrix_140D864B0 tIdentity;
    if ((unsigned long long)pIdentity & 0xF)
    {
        memcpy(&tIdentity, &g_00000001415CFDE0, sizeof(tIdentity));
        pIdentity = &tIdentity;
    }
    Matrix_140D864B0* pMatrices = pWorld->pMatrices;
    Matrix_140D864B0* pOut = pMatrices;
    Bone_140D864B0* pBone = pSkeleton->pBones;
    PoseEntry_140D864B0* pEntry = pPose->pEntries;
    for (int i = 0; i < nBones; ++pBone, ++pOut, ++pEntry, ++i)
    {
        const Matrix_140D864B0* pParent = pBone->nParent == -1 ? pIdentity : &pMatrices[pBone->nParent];
        sub_0000000140D86120((Source_140D86120*)(i < nPosed ? pEntry->tLocal : pBone->tLocal), (void*)pParent, pOut);
    }
}
