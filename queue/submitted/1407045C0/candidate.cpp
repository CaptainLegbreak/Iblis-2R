#include <emmintrin.h>

template<class T> inline const T& Min(const T& a, const T& b) { return b > a ? a : b; }

struct Body_1407045C0
{
    int nIndex;                             // 0x000
    char aUnk0x004[0x2C];                   // 0x004
    __m128 vLinear;                         // 0x030
    __m128 vAngular;                        // 0x040
    char aUnk0x050[0x148];                  // 0x050
    unsigned short nGeneration;             // 0x198
    char aUnk0x19A[0x26];                   // 0x19A
};
struct World_1407045C0
{
    char aUnk0x000[0x5F8];                  // 0x000
    Body_1407045C0* pBodies;                // 0x5F8
    char aUnk0x600[4];                      // 0x600
    int nBodies;                            // 0x604
};
struct BodyId_1407045C0
{
    int nIndex;                             // 0x00
    unsigned short nGeneration;             // 0x04
    unsigned short nWorld;                  // 0x06
};
#pragma pack(push, 4)
struct Bone_1407045C0
{
    char aUnk0x00[0x20];                    // 0x00
    float fStillTime;                       // 0x20
    char aUnk0x24[0x10];                    // 0x24
    BodyId_1407045C0 tBody;                 // 0x34
    int n3C;                                // 0x3C
};
#pragma pack(pop)
struct Skeleton_1407045C0
{
    char aUnk0x00[0x18];                    // 0x000
    Bone_1407045C0* pBones;                 // 0x018
    int n20;                                // 0x020
    int nBones;                             // 0x024
    char aUnk0x28[0x118];                   // 0x028
    Skeleton_1407045C0* pChild;             // 0x140
    void* p148;                             // 0x148
    Skeleton_1407045C0* pNext;              // 0x150

    Bone_1407045C0& GetBone(int nBone) { return pBones[nBone]; }
};

struct Item;
static Item** g_00000001418A7498;   // 0x00000001418A7498
static const __m128 g_0000000141577E20 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577E20

// Writes the table, which tells the compiler that it is no constant.
void SetWorlds_1407045C0(Item** p) { g_00000001418A7498 = p; }
inline World_1407045C0* GetWorld(BodyId_1407045C0 tBody) { return reinterpret_cast<World_1407045C0*>(g_00000001418A7498[tBody.nWorld]); }
inline __m128 GetLinearVelocity(BodyId_1407045C0 tBody)
{
    if (0x800 > tBody.nWorld)
    {
        World_1407045C0* pWorld = GetWorld(tBody);
        if (pWorld && static_cast<unsigned int>(tBody.nIndex) != 0xFFFFFFFF && tBody.nIndex >= 0 && tBody.nIndex < pWorld->nBodies
            && pWorld->pBodies[tBody.nIndex].nIndex == tBody.nIndex && tBody.nGeneration == GetWorld(tBody)->pBodies[tBody.nIndex].nGeneration)
            return GetWorld(tBody)->pBodies[tBody.nIndex].vLinear;
    }
    return g_0000000141577E20;
}
inline __m128 GetAngularVelocity(BodyId_1407045C0 tBody)
{
    if (0x800 > tBody.nWorld)
    {
        World_1407045C0* pWorld = GetWorld(tBody);
        if (pWorld && static_cast<unsigned int>(tBody.nIndex) != 0xFFFFFFFF && tBody.nIndex >= 0 && tBody.nIndex < pWorld->nBodies
            && pWorld->pBodies[tBody.nIndex].nIndex == tBody.nIndex && tBody.nGeneration == GetWorld(tBody)->pBodies[tBody.nIndex].nGeneration)
            return GetWorld(tBody)->pBodies[tBody.nIndex].vAngular;
    }
    return g_0000000141577E20;
}
inline __m128 LengthSquared(__m128 v)
{
    v = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    v = _mm_add_ss(v, t);
    return _mm_shuffle_ps(v, v, 0);
}
inline bool IsGreater(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(b, a)) == 15; }

// Counts how long each bone and those of its children have been still and gives the shortest time.
// 0x00000001407045C0
void sub_00000001407045C0(Skeleton_1407045C0* pSkeleton, float fSeconds, float* pStillTime)
{
    const __m128 vLinearLimit = _mm_set1_ps(0.026909776f);
    const __m128 vAngularLimit = _mm_set1_ps(0.00761543633f);
    const int nBones = pSkeleton->nBones;
    for (int i = 0; i < nBones; ++i)
    {
        const BodyId_1407045C0 tBody = pSkeleton->GetBone(i).tBody;
        const __m128 vLinear = GetLinearVelocity(tBody);
        const __m128 vAngular = GetAngularVelocity(tBody);
        if (IsGreater(LengthSquared(vAngular), vAngularLimit) || IsGreater(LengthSquared(vLinear), vLinearLimit))
        {
            pSkeleton->GetBone(i).fStillTime = 0.0f;
            *pStillTime = 0.0f;
        }
        else
        {
            float& rStillTime = pSkeleton->GetBone(i).fStillTime;
            rStillTime += fSeconds;
            *pStillTime = Min(*pStillTime, rStillTime);
        }
    }
    for (Skeleton_1407045C0* pChild = pSkeleton->pChild; pChild; pChild = pChild->pNext)
        sub_00000001407045C0(pChild, fSeconds, pStillTime);
}
