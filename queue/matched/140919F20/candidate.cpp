// Fills the two pose buffers of a track: from its cached keys when it has them, else by sampling the skeleton.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
struct Bone_140919F20 { float a[12]; };
struct Pair_140919F20 { int nFirst; int nSecond; };
struct Track_140919F20
{
    void* p00;                      // 0x00
    int nBones;                     // 0x08
    int a0C[4];                     // 0x0C
    Pair_140919F20 tRange;          // 0x1C
    Pair_140919F20 tKey;            // 0x24
};
struct Cache_140919F20
{
    void* p00;                      // 0x00
    Bone_140919F20* pFirst;         // 0x08
    Bone_140919F20* pSecond;        // 0x10
};
struct Skeleton_140919F20
{
    unsigned char a00[0x20];
    void* pFirst;                   // 0x20
    void* pSecond;                  // 0x28
};
struct Animator_140919F20
{
    unsigned char a00[0x28];
    Skeleton_140919F20* pSkeleton;  // 0x28
    unsigned char a30[0x2A8];
    Track_140919F20** ppTracks;     // 0x2D8
    unsigned char a2E0[0x30];
    Cache_140919F20** ppCaches;     // 0x310
};
void sub_0000000140E0A330(Pair_140919F20 tRange, void* pSource, Pair_140919F20 tKey, int nCount, Bone_140919F20* pOutput);   // 0x0000000140E0A330

inline const int& Min(const int& a, const int& b) { return b < a ? b : a; }


// 0x0000000140919F20
void sub_0000000140919F20(Animator_140919F20* pAnimator, unsigned int nTrack, Bone_140919F20* pFirst, Bone_140919F20* pSecond, int nMax)
{
    const Skeleton_140919F20* pSkeleton = pAnimator->pSkeleton;
    if (!pSkeleton)
        return;
    
    const Track_140919F20* pTrack = pAnimator->ppTracks[nTrack];
    int nBones = pTrack->nBones;
    const Cache_140919F20* pCache = pAnimator->ppCaches[nTrack];
    
    const Bone_140919F20* pBones = pCache->pFirst;
    if (pBones)
    
    {
        memcpy(pFirst, pBones, Min(nBones, nMax) * sizeof(Bone_140919F20));
        
        memcpy(pSecond, pAnimator->ppCaches[nTrack]->pSecond, Min(pAnimator->ppTracks[nTrack]->nBones, nMax) * sizeof(Bone_140919F20));
    }
    else
    {
        const Pair_140919F20 tKey = pTrack->tKey;
        const Pair_140919F20 tRange = pTrack->tRange;
        nBones = Min(nBones, nMax);
        sub_0000000140E0A330(tRange, pSkeleton->pFirst, tKey, nBones, pFirst);
        sub_0000000140E0A330(tRange, pAnimator->pSkeleton->pSecond, tKey, nBones, pSecond);
    }
}
