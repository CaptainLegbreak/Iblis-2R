// Sets a channel's gain: when the owner allows gain and the value changes, writes it into the current mix page's gain
// table (under the page lock when more than one thread mixes) and keeps the page's count of channels not at unity gain
// in step; then remembers the value.
#include <intrin.h>

struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct MixPage_140F05020
{
    char pad000[0x28];
    float* pGains;                          // 0x28
    char pad030[0x150];
    long volatile nOffUnity;                // 0x180
};

struct MixPages_140F05020
{
    char pad00[0x08];
    MixPage_140F05020** ppPages;            // 0x08
    unsigned int nThreads;                  // 0x10
    char pad14[0x04];
    unsigned int nCurrent;                  // 0x18
    char pad1C[0x04];
    void* pLock;                            // 0x20 (SRW lock)

    MixPage_140F05020* Current() { return ppPages[nCurrent]; }
};

struct Mixer_140F05020
{
    char pad000[0x290];
    MixPages_140F05020* pPages;             // 0x290
};

struct Desc_140F05020
{
    char pad000[0x164];
    unsigned char nFlags;                   // 0x164
};

struct Channel_140F05020
{
    char pad00[0x38];
    int nIndex;                             // 0x38
    char pad3C[0x04];
    Desc_140F05020* pDesc;                  // 0x40
    char pad48[0x48];
    Mixer_140F05020* pMixer;                // 0x90
    char pad98[0x0C];
    float fGain;                            // 0xA4

    void sub_0000000140F05020(float fGain);
};

// 0x0000000140F05020
void Channel_140F05020::sub_0000000140F05020(float fNewGain)
{
    if (!(pDesc->nFlags & 4))
        return;
    if (fNewGain == fGain)
        return;
    if (nIndex >= 0)
    {
        MixPages_140F05020** ppPages = &pMixer->pPages;
        if ((*ppPages)->nThreads > 1)
            AcquireSRWLockShared((_RTL_SRWLOCK*)&(*ppPages)->pLock);
        pMixer->pPages->Current()->pGains[(unsigned int)nIndex] = fNewGain;
        bool bWasUnity = fGain == 1.0f;
        bool bIsUnity = fNewGain == 1.0f;
        if (bWasUnity)
        {
            if (!bIsUnity)
                _InterlockedIncrement(&pMixer->pPages->Current()->nOffUnity);
        }
        else if (bIsUnity)
            _InterlockedDecrement(&pMixer->pPages->Current()->nOffUnity);
        if ((*ppPages)->nThreads > 1)
            ReleaseSRWLockShared((_RTL_SRWLOCK*)&(*ppPages)->pLock);
    }
    fGain = fNewGain;
}
