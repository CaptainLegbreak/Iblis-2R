struct Vec3_140E90050
{
    float x, y, z;
};
struct Vec4_140E90050
{
    float x, y, z, w;
};
Vec3_140E90050* sub_0000000140E90050(Vec3_140E90050* pOut, const Vec4_140E90050* pIn);   // 0x0000000140E90050

class Params_140E90760
{
public:
    Params_140E90760() {}
    float x, y, z;
};
void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned long long nCount);   // 0x0000000140794420

struct Bone_140E90760;
struct Output_140E90760;
void sub_0000000140E909F0(Vec3_140E90050* pParams, Bone_140E90760* pBone, Output_140E90760* pOut);   // 0x0000000140E909F0
void sub_0000000140E90E60(Vec3_140E90050* pParams, Bone_140E90760* pBone, Output_140E90760* pOut);   // 0x0000000140E90E60

extern Vec4_140E90050 g_0000000141DCBDC8;   // 0x0000000141DCBDC8

struct Bone_140E90760
{
    char aData[0x1F8];
};

struct Skeleton_140E90760
{
    char aUnk000[0x70];
    Vec4_140E90050* pParams;                // 0x70
    char aUnk078[0x298 - 0x78];
    unsigned int* pIndices;                 // 0x298
    char aUnk2A0[0x2A8 - 0x2A0];
    unsigned int nIndices;                  // 0x2A8
    char aUnk2AC[0x2B0 - 0x2AC];
    Bone_140E90760* pBones;                 // 0x2B0
};

struct Instance_140E90760
{
    char aUnk00[0x10];
    Skeleton_140E90760* pSkeleton;          // 0x10
    char aUnk18[0x40 - 0x18];
    Vec4_140E90050* pParams;                // 0x40

    Skeleton_140E90760* GetSkeleton()
    {
        if (!this)
            return nullptr;
        return pSkeleton;
    }
    const Vec4_140E90050* GetParams()
    {
        if (pParams)
            return pParams;
        if (pSkeleton->pParams)
            return pSkeleton->pParams;
        return &g_0000000141DCBDC8;
    }
};

struct Output_140E90760
{
    char aUnk00[0x10];
    unsigned int* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18
    char aUnk1C[0x20 - 0x1C];
    Instance_140E90760* pInstance;          // 0x20

    int Evaluate();
};

// Fills the output: with no bones every value is the first parameter word; otherwise the parameters are prepared
// and the first bone starts the output, each later bone adds to it.
// 0x0000000140E90760
int Output_140E90760::Evaluate()
{
    Instance_140E90760* pLocalInstance = pInstance;
    Skeleton_140E90760* pSkeleton = pLocalInstance->GetSkeleton();
    const Vec4_140E90050* pParamsIn = pLocalInstance->GetParams();
    if (!pValues || !nCount)
        return 0;

    if (!pSkeleton->nIndices)
    {
        sub_0000000140794420(pValues, *(const unsigned int*)pParamsIn, nCount);
        return 0;
    }

    Params_140E90760 tParams;
    sub_0000000140E90050((Vec3_140E90050*)&tParams, pParamsIn);
    sub_0000000140E909F0((Vec3_140E90050*)&tParams, &pSkeleton->pBones[pSkeleton->pIndices[0]], this);
    unsigned int nIndices = pSkeleton->nIndices;
    for (unsigned int i = 1; i < nIndices; ++i)
        sub_0000000140E90E60((Vec3_140E90050*)&tParams, &pSkeleton->pBones[pSkeleton->pIndices[i]], this);
    return 0;
}
