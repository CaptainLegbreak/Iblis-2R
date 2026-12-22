typedef void* (*Fn_140E34DC0)(void* pC, void* pA, void* pB);
extern Fn_140E34DC0 g_0000000141999FE8;   // 0x0000000141999FE8

#pragma pack(push, 4)
// One bone of the skeleton; its inverse world matrix starts at 0x50.
struct Bone_140E0A330
{
    char pad00[0x50];
    float aInverseWorld[16];                // 0x50
    char pad90[0x14];
};

struct Skeleton_140E0A330
{
    char pad00[8];
    int nBoneCount;                         // 0x08
    Bone_140E0A330* pBones;                 // 0x0C
};

struct WorldPose_140E0A330
{
    int nBoneCount;                         // 0x00
    float (*pWorld)[16];                    // 0x04
};
#pragma pack(pop)

// Builds one 3x4 composite matrix for each listed bone into a 16-byte aligned buffer.
// 0x0000000140E0A330
void sub_0000000140E0A330(Skeleton_140E0A330* pSkeleton, WorldPose_140E0A330* pPose, int* pIndices, int nCount, float* pOut)
{ int& l_nCount = nCount;
    if (!pOut || !pIndices || l_nCount < 0 || l_nCount > pSkeleton->nBoneCount || l_nCount > pPose->nBoneCount
        || ((unsigned long long)pOut & 0xF) != 0)
        return;
    float (*pWorld)[16] = pPose->pWorld;
    Bone_140E0A330* pBones = pSkeleton->pBones;
    for (int i = 0; i < l_nCount; ++i)
    {
        int nBone = pIndices[i];
        g_0000000141999FE8(pOut, pBones[nBone].aInverseWorld, pWorld[nBone]);
        pOut += 12;
    }
}
