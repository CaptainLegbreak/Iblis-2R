struct Vec3_140F14380
{
    float x, y, z;
};
struct Vec4_140F14380
{
    float x, y, z, w;
};
Vec3_140F14380* sub_0000000140F14380(Vec3_140F14380* pOut, const Vec4_140F14380* pIn);   // 0x0000000140F14380

class Params_140F14A90
{
public:
    Params_140F14A90() {}
    float x, y, z;
};
void sub_0000000140805540(unsigned int* pValues, unsigned int nValue, unsigned long long nCount);   // 0x0000000140805540

struct Bone_140F14A90;
struct Output_140F14A90;
void sub_0000000140F14D20(Vec3_140F14380* pParams, Bone_140F14A90* pBone, Output_140F14A90* pOut);   // 0x0000000140F14D20
void sub_0000000140F15190(Vec3_140F14380* pParams, Bone_140F14A90* pBone, Output_140F14A90* pOut);   // 0x0000000140F15190

extern Vec4_140F14380 g_0000000141EBB198;   // 0x0000000141EBB198

struct Bone_140F14A90
{
    char aData[0x1F8];
};

struct Skeleton_140F14A90
{
    char aUnk000[0x70];
    Vec4_140F14380* pParams;                // 0x70
    char aUnk078[0x298 - 0x78];
    unsigned int* pIndices;                 // 0x298
    char aUnk2A0[0x2A8 - 0x2A0];
    unsigned int nIndices;                  // 0x2A8
    char aUnk2AC[0x2B0 - 0x2AC];
    Bone_140F14A90* pBones;                 // 0x2B0
};

struct Instance_140F14A90
{
    char aUnk00[0x10];
    Skeleton_140F14A90* pSkeleton;          // 0x10
    char aUnk18[0x40 - 0x18];
    Vec4_140F14380* pParams;                // 0x40

    Skeleton_140F14A90* GetSkeleton()
    {
        if (!this)
            return nullptr;
        return pSkeleton;
    }
    const Vec4_140F14380* GetParams()
    {
        if (pParams)
            return pParams;
        if (pSkeleton->pParams)
            return pSkeleton->pParams;
        return &g_0000000141EBB198;
    }
};

struct Output_140F14A90
{
    char aUnk00[0x10];
    unsigned int* pValues;                  // 0x10
    unsigned int nCount;                    // 0x18
    char aUnk1C[0x20 - 0x1C];
    Instance_140F14A90* pInstance;          // 0x20

    int Evaluate();
};

// Fills the output: with no bones every value is the first parameter word; otherwise the parameters are prepared
// and the first bone starts the output, each later bone adds to it.
// 0x0000000140F14A90
int Output_140F14A90::Evaluate()
{
    Instance_140F14A90* pLocalInstance = pInstance;
    Skeleton_140F14A90* pSkeleton = pLocalInstance->GetSkeleton();
    const Vec4_140F14380* pParamsIn = pLocalInstance->GetParams();
    if (!pValues || !nCount)
        return 0;

    if (!pSkeleton->nIndices)
    {
        sub_0000000140805540(pValues, *(const unsigned int*)pParamsIn, nCount);
        return 0;
    }

    Params_140F14A90 tParams;
    sub_0000000140F14380((Vec3_140F14380*)&tParams, pParamsIn);
    sub_0000000140F14D20((Vec3_140F14380*)&tParams, &pSkeleton->pBones[pSkeleton->pIndices[0]], this);
    unsigned int nIndices = pSkeleton->nIndices;
    for (unsigned int i = 1; i < nIndices; ++i)
        sub_0000000140F15190((Vec3_140F14380*)&tParams, &pSkeleton->pBones[pSkeleton->pIndices[i]], this);
    return 0;
}
