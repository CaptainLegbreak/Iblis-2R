// Fills the two pose buffers of a track: from its cached keys when it has them, else by sampling the skeleton.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
struct Bone_1408A8910 { float a[12]; };
struct Pair_1408A8910 { int nFirst; int nSecond; };
struct Track_1408A8910
{
    void* p00;                      // 0x00
    int nBones;                     // 0x08
    int a0C[4];                     // 0x0C
    Pair_1408A8910 tRange;          // 0x1C
    Pair_1408A8910 tKey;            // 0x24
};
struct Cache_1408A8910
{
    void* p00;                      // 0x00
    Bone_1408A8910* pFirst;         // 0x08
    Bone_1408A8910* pSecond;        // 0x10
};
struct Skeleton_1408A8910
{
    unsigned char a00[0x20];
    void* pFirst;                   // 0x20
    void* pSecond;                  // 0x28
};
struct Animator_1408A8910
{
    unsigned char a00[0x28];
    Skeleton_1408A8910* pSkeleton;  // 0x28
    unsigned char a30[0x2A8];
    Track_1408A8910** ppTracks;     // 0x2D8
    unsigned char a2E0[0x30];
    Cache_1408A8910** ppCaches;     // 0x310
};
void sub_0000000140D86060(Pair_1408A8910 tRange, void* pSource, Pair_1408A8910 tKey, int nCount, Bone_1408A8910* pOutput);   // 0x0000000140D86060

inline const int& Min(const int& a, const int& b) { return b < a ? b : a; }


// 0x00000001408A8910
void sub_00000001408A8910(Animator_1408A8910* pAnimator, unsigned int nTrack, Bone_1408A8910* pFirst, Bone_1408A8910* pSecond, int nMax)
{
    const Skeleton_1408A8910* pSkeleton = pAnimator->pSkeleton;
    if (!pSkeleton)
        return;
    
    const Track_1408A8910* pTrack = pAnimator->ppTracks[nTrack];
    int nBones = pTrack->nBones;
    const Cache_1408A8910* pCache = pAnimator->ppCaches[nTrack];
    
    const Bone_1408A8910* pBones = pCache->pFirst;
    if (pBones)
    
    {
        memcpy(pFirst, pBones, Min(nBones, nMax) * sizeof(Bone_1408A8910));
        
        memcpy(pSecond, pAnimator->ppCaches[nTrack]->pSecond, Min(pAnimator->ppTracks[nTrack]->nBones, nMax) * sizeof(Bone_1408A8910));
    }
    else
    {
        const Pair_1408A8910 tKey = pTrack->tKey;
        const Pair_1408A8910 tRange = pTrack->tRange;
        nBones = Min(nBones, nMax);
        sub_0000000140D86060(tRange, pSkeleton->pFirst, tKey, nBones, pFirst);
        sub_0000000140D86060(tRange, pAnimator->pSkeleton->pSecond, tKey, nBones, pSecond);
    }
}
