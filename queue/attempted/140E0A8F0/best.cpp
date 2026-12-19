typedef void* (*Fn_140E34DA0)(void*, void*, void*);
extern Fn_140E34DA0 g_0000000141999868;   // 0x0000000141999868

struct Matrix_140E0A8F0
{
    float m[16];
};

struct Bone_140E0A8F0
{
    char _unk0x00[0x50];
    Matrix_140E0A8F0 tMatrix;           // 0x50
    char _unk0x90[0xA4 - 0x90];
};

#pragma pack(push, 4)
struct Pose_140E0A8F0
{
    int nCount;                         // 0x00
    Matrix_140E0A8F0* pIn;              // 0x04
    Matrix_140E0A8F0* pOut;             // 0x0C
};

struct Skeleton_140E0A8F0
{
    char _unk0x00[0xC];
    Bone_140E0A8F0* pBones;             // 0x0C

    Skeleton_140E0A8F0& Transform(int nFirst, int nCount, Pose_140E0A8F0& tPose);
};
#pragma pack(pop)

// Combines each bone's matrix in [nFirst, nFirst + nCount) with the pose's input matrix into its output matrix.
// 0x0000000140E0A8F0
Skeleton_140E0A8F0& Skeleton_140E0A8F0::Transform(int nFirst, int nCount, Pose_140E0A8F0& tPose)
{
    int nEnd = nFirst + nCount;
    if (tPose.pOut && nFirst >= 0 && nCount >= 0 && nEnd >= 0 && nEnd <= tPose.nCount)
    {
        for (int i = nFirst; i < nEnd; ++i)
            g_0000000141999868(&tPose.pOut[i], &pBones[i].tMatrix, &tPose.pIn[i]);
    }
    return *this;
}
