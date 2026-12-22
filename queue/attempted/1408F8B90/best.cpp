#include <atomic>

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
float sub_00000001408F9000(Owner_1408F9000* pOwner);   // 0x00000001408F9000
void sub_00000001408FA230(Owner_1408F9000* pOwner);   // 0x00000001408FA230
void sub_00000001408F8B90(Owner_1408F9000* pOwner);

// 0x00000001408F8B90
void sub_00000001408F8B90(Owner_1408F9000* pOwner)
{
    if (pOwner->pSound) {
        Guard_1408F8B90 tGuard(&g_0000000141E4F7D0);
        Sound_1408F8B90* pSound = pOwner->pSound;
        if (pSound->IsOneShot() && pSound->IsDone() == true) {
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
    if (!pOwner->bFinished && sub_00000001408F9000(pOwner) < 1.1920928955078125e-07f) {
        pOwner->bFinished = true;
        pOwner->bChanged = true;
    }
}
