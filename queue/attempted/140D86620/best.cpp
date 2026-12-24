typedef void* (*Fn_140DB0AD0)(void*, void*, void*);
extern Fn_140DB0AD0 g_00000001418AA4E8;   // 0x00000001418AA4E8

struct Matrix_140D86620
{
    float m[16];
};

struct Bone_140D86620
{
    char _unk0x00[0x50];
    Matrix_140D86620 tMatrix;           // 0x50
    char _unk0x90[0xA4 - 0x90];
};

#pragma pack(push, 4)
struct Pose_140D86620
{
    int nCount;                         // 0x00
    Matrix_140D86620* pIn;              // 0x04
    Matrix_140D86620* pOut;             // 0x0C
};

struct Skeleton_140D86620
{
    char _unk0x00[0xC];
    Bone_140D86620* pBones;             // 0x0C

    Skeleton_140D86620& Transform(int nFirst, int nCount, Pose_140D86620& tPose);
};
#pragma pack(pop)

// Combines each bone's matrix in [nFirst, nFirst + nCount) with the pose's input matrix into its output matrix.
// 0x0000000140D86620
Skeleton_140D86620& Skeleton_140D86620::Transform(int nFirst, int nCount, Pose_140D86620& tPose)
{
    int nEnd = nFirst + nCount;
    if (tPose.pOut && nFirst >= 0 && nCount >= 0 && nEnd >= 0 && nEnd <= tPose.nCount)
    {
        for (int i = nFirst; i < nEnd; ++i)
            g_00000001418AA4E8(&tPose.pOut[i], &pBones[i].tMatrix, &tPose.pIn[i]);
    }
    return *this;
}
