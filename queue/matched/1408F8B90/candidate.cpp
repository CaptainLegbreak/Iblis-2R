#include <atomic>
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_1408F9000
{
struct Animation_1408F9000
{
    char unk0x00[0x88];
    float fDelta;                           // 0x88
    float fPosition;                        // 0x8C
    float fRate;                            // 0x90
    float fLength;                          // 0x94
    int nIndex;                             // 0x98
    int nCount;                             // 0x9C
};

// Folds a position outside the current loop back into range, stepping the loop index.
// 0x0000000140E0AD60
static __declspec(noinline) void sub_0000000140E0AD60(Animation_1408F9000* pAnim)
{
    const float fPosition = pAnim->fPosition;
    const float fLength = pAnim->fLength;
    const int nOld = pAnim->nIndex;
    const int nCount = pAnim->nCount;
    int nIndex = nOld + (int)(fPosition / fLength);
    if (fPosition < 0.0f)
        --nIndex;
    if (nCount)
        nIndex = nIndex < 0 ? 0 : nIndex >= nCount ? nCount - 1 : nIndex;
    const int nStep = nIndex - nOld;
    if (nStep)
    {
        pAnim->nIndex = nIndex;
        pAnim->fPosition = fPosition - (float)nStep * fLength;
    }
}

// Applies the pending time step and returns the position.
// 0x0000000140E0B020
static __declspec(noinline) float sub_0000000140E0B020(Animation_1408F9000* pAnim)
{
    float fPosition = pAnim->fDelta;
    if (fPosition != 0.0f)
    {
        fPosition = fPosition * pAnim->fRate + pAnim->fPosition;
        pAnim->fPosition = fPosition;
        if (fPosition < 0.0f)
        {
            if (!pAnim->nCount || pAnim->nIndex > 0)
                sub_0000000140E0AD60(pAnim);
        }
        else if (fPosition >= pAnim->fLength)
        {
            if (!pAnim->nCount || pAnim->nIndex < pAnim->nCount - 1)
                sub_0000000140E0AD60(pAnim);
        }
        pAnim->fDelta = 0.0f;
    }
    return pAnim->fPosition;
}

struct Owner_1408F9000
{
    void* unk0x00;
    Animation_1408F9000* pAnim;             // 0x08
};

// The time left until the animation's last loop ends, or a huge value when it never ends.
// 0x00000001408F9000
static __declspec(noinline) float sub_00000001408F9000(Owner_1408F9000* pOwner)
{
    Animation_1408F9000* pAnim = pOwner->pAnim;
    float fResult = 0.0f;
    if (pAnim)
    {
        const float fPosition = sub_0000000140E0B020(pAnim);
        const int nCount = pAnim->nCount;
        if (nCount)
        {
            const float fRate = pAnim->fRate;
            if (fRate > 0.0f)
            {
                const int nIndex = pAnim->nIndex;
                if (nIndex < nCount)
                {
                    const float fLength = pAnim->fLength;
                    const float fLoop = fLength / fRate;
                    const float fRest = (fLength - fPosition) / fRate;
                    fResult = (float)(nCount - nIndex - 1) * fLoop + fRest;
                }
                goto Done;
            }
            if (fRate < 0.0f)
            {
                const int nIndex = pAnim->nIndex;
                if (nIndex >= 0)
                    fResult = fPosition / -fRate - pAnim->fLength / fRate * (float)nIndex;
                goto Done;
            }
        }
        fResult = 1.914088111106183e+38f;
    Done:
        return fResult;
    }
    return 0.0f;
}
}

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) unsigned char TryAcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141E4F7D0;   // 0x0000000141E4F7D0
void sub_0000000140E0AF10(void*);   // 0x0000000140E0AF10

// std::lock_guard over the shared SRW lock (try first, then block).
struct Guard_1408F8B90
{
    _RTL_SRWLOCK* pLock;
    explicit Guard_1408F8B90(_RTL_SRWLOCK* p) : pLock(p)
    {
        if (TryAcquireSRWLockExclusive(p) != 1)
            AcquireSRWLockExclusive(p);
    }
    ~Guard_1408F8B90() { ReleaseSRWLockExclusive(pLock); }
};

struct Sound_1408F8B90
{
    char pad0[0x80];
    unsigned int nFlags;                    // 0x80
    float fPosition;                        // 0x84
    char pad88[0xA0 - 0x88];
    float fLength;                          // 0xA0

    bool IsOneShot() const { return (nFlags >> 1) & 1; }
    bool IsDone() const { return fPosition >= fLength; }
};
struct Source_1408F8B90
{
    int nState;                             // 0x00
};

struct Owner_1408F9000
{
    Sound_1408F8B90* pSound;                // 0x00
    char pad08[8];
    Source_1408F8B90* pSource;              // 0x10
    char pad18[0x60 - 0x18];
    bool bFinished;                         // 0x60
    char pad61[8];
    std::atomic<bool> bChanged;             // 0x69
};
void sub_00000001408FA230(Owner_1408F9000* pOwner);   // 0x00000001408FA230
void sub_00000001408F8B90(Owner_1408F9000* pOwner);

// 0x00000001408F8B90
void sub_00000001408F8B90(Owner_1408F9000* pOwner)
{
    if (pOwner->pSound) {
        Guard_1408F8B90 tGuard(&g_0000000141E4F7D0);
        Sound_1408F8B90* pSound = pOwner->pSound;
        bool bDone = false;
        if (pSound->IsOneShot())
            bDone = pSound->IsDone();
        if (bDone) {
            sub_0000000140E0AF10(pSound);
            pOwner->pSound = nullptr;
            pOwner->bChanged = true;
        }
    }
    if (pOwner->pSource) {
        Guard_1408F8B90 tGuard(&g_0000000141E4F7D0);
        if (pOwner->pSource->nState == 4) {
            sub_00000001408FA230(pOwner);
            pOwner->bChanged = true;
        }
    }
    if (!pOwner->bFinished && (float)Known_1408F9000::sub_00000001408F9000((Known_1408F9000::Owner_1408F9000*)pOwner) < 1.1920928955078125e-07f) {
        pOwner->bFinished = true;
        pOwner->bChanged = true;
    }
}
