// Updates a playing sound's channel from its descriptor: volume scaled by the music or master
// settings, distance falloff and pan for positioned sounds, position and pitch; skips the channel
// when nothing changed since the last update.
#include "D2Assert.h"

extern "C" float __cdecl sqrtf(float);
extern "C" float __cdecl logf(float);
extern "C" float __cdecl powf(float, float);
extern "C" int __cdecl memcmp(const void*, const void*, unsigned long long);
#pragma intrinsic(sqrtf, memcmp)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

#pragma pack(push, 1)
struct SoundsTxt_14016F900
{
    char aUnk000[0x9E];
    int nRange;                                 // 0x9E
    char aUnk0A2[0xAF - 0xA2];
    unsigned char nFlags;                       // 0xAF
    unsigned char nFlags2;                      // 0xB0
    char aUnk0B1[0xBB - 0xB1];
    int nAlternateId;                           // 0xBB
    char aUnk0BF[0x138 - 0xBF];
};
#pragma pack(pop)

struct Tables_14016F900
{
    char aUnk000[0x518];
    SoundsTxt_14016F900* pSounds;               // 0x518
    int nSounds;                                // 0x520
};

extern Tables_14016F900* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046

struct Range_14016F900
{
    float fMin;
    float fMax;
};

extern Range_14016F900* g_0000000141D39CE0;          // 0x0000000141D39CE0
extern unsigned long long g_0000000141D39CE8;        // 0x0000000141D39CE8
extern float g_0000000141D39CBC;                     // 0x0000000141D39CBC
extern int g_0000000141E073DC;                       // 0x0000000141E073DC
extern int g_000000014189D3EC;                       // 0x000000014189D3EC
extern int g_000000014189D62C;                       // 0x000000014189D62C

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140141BD0();   // 0x0000000140141BD0
int sub_00000001407B2D20(void* pSetting);   // 0x00000001407B2D20
bool sub_000000014016E5B0(int nId);   // 0x000000014016E5B0

struct Channel_14016F900
{
    _RTL_SRWLOCK tLock;                         // 0x00
    char aUnk08[0x1C];
    float fVolume;                              // 0x24
    float fPan;                                 // 0x28
    char aUnk2C[0x1C];
    float fPitch;                               // 0x48
    char aUnk4C[0x19];
    bool bChanged;                              // 0x65
};

struct Vector_14016F900
{
    float fX;
    float fY;
    float fZ;
};

struct SoundDesc_14016F900
{
    char aUnk00[0x04];
    int nSoundId;                               // 0x04
    char aUnk08[0x0C];
    Vector_14016F900 vPos;                      // 0x14
    char aUnk20[0x04];
    int nVolume;                                // 0x24
    float fPitch;                               // 0x28
};

#pragma pack(push, 4)
struct Sound_14016F900
{
    Channel_14016F900* pChannel;                // 0x00
    char aUnk08[0x08];
    int nFlags;                                 // 0x10
    SoundDesc_14016F900* pDesc;                 // 0x14
    Vector_14016F900 vPos;                      // 0x1C
    int nVolume;                                // 0x28
    int nScale;                                 // 0x2C
    float fPitch;                               // 0x30
};
#pragma pack(pop)

void sub_00000001405DE430(Sound_14016F900* pSound, float fX, float fY, float fZ);   // 0x00000001405DE430
void sub_00000001405DE340(Sound_14016F900* pSound, int nLevel);   // 0x00000001405DE340

static __forceinline SoundsTxt_14016F900* GetSoundsTxt_14016F900(int nId)
{
    Tables_14016F900* pTables = g_0000000141D259F0;
    int nSounds = pTables->nSounds;
    if (!nSounds || nId < 0 || nId >= nSounds)
        return nullptr;
    SoundsTxt_14016F900* pRecord = &pTables->pSounds[nId];
    if (g_0000000141C79046)
    {
        int nAlternateId = pRecord->nAlternateId;
        if (nAlternateId > 0 && nAlternateId < nSounds)
            pRecord = &pTables->pSounds[nAlternateId];
    }
    return pRecord;
}

static __forceinline Range_14016F900* GetRange_14016F900(int nId)
{
    SoundsTxt_14016F900* pRecord = GetSoundsTxt_14016F900(nId);
    int nRange = 1;
    if (pRecord && pRecord->nRange >= 0 && (unsigned long long)pRecord->nRange < g_0000000141D39CE8)
        nRange = pRecord->nRange;
    return &g_0000000141D39CE0[nRange];
}

static __forceinline void SetChannelFloat_14016F900(Channel_14016F900* pChannel, float* pValue, float fValue)
{
    AcquireSRWLockExclusive(&pChannel->tLock);
    bool bChanged = pChannel->bChanged || *pValue != fValue;
    *pValue = fValue;
    pChannel->bChanged = bChanged;
    ReleaseSRWLockExclusive(&pChannel->tLock);
}

static __forceinline int Clamp255_14016F900(int n)
{
    if (n < 0)
        n = 0;
    return n < 255 ? n : 255;
}

// 0x000000014016F900
void sub_000000014016F900(Sound_14016F900* pSound, bool bForce)
{
    SoundDesc_14016F900* pDesc = pSound->pDesc;
    D2_ASSERT(pDesc);

    SoundsTxt_14016F900* pRecord = GetSoundsTxt_14016F900(pDesc->nSoundId);
    int nVolume = pDesc->nVolume;
    if (pRecord->nFlags2 & 8)
        nVolume = nVolume * sub_00000001407B2D20(sub_0000000140141BD0()) / 100;

    if (g_000000014189D3EC != 100 && !sub_000000014016E5B0(pDesc->nSoundId))
    {
        SoundsTxt_14016F900* pCheck = GetSoundsTxt_14016F900(pDesc->nSoundId);
        if (!pCheck || !(pCheck->nFlags & 4))
        {
            pCheck = GetSoundsTxt_14016F900(pDesc->nSoundId);
            if (!pCheck || !(pCheck->nFlags & 0x10))
                nVolume = nVolume * g_000000014189D3EC / 100;
        }
    }

    if (g_000000014189D62C != 100 && !(pRecord->nFlags2 & 4))
        nVolume = nVolume * g_000000014189D62C / 100;

    if (!bForce && nVolume == pSound->nVolume && pDesc->fPitch == pSound->fPitch)
    {
        int nCurrent;
        Channel_14016F900* pChannel = pSound->pChannel;
        if (!pChannel)
        {
            nCurrent = 0;
        }
        else
        {
            AcquireSRWLockExclusive(&pChannel->tLock);
            nCurrent = (int)(pChannel->fVolume * 255.0f);
            ReleaseSRWLockExclusive(&pChannel->tLock);
        }
        if (nCurrent == nVolume && !memcmp(&pDesc->vPos, &pSound->vPos, sizeof(Vector_14016F900)))
            return;
    }

    float fX = pDesc->vPos.fX;
    float fY = pDesc->vPos.fY;
    float fZ = pDesc->vPos.fZ;
    float fScale = g_0000000141D39CBC;
    int nLevel = nVolume * pSound->nScale / 255;
    if (!g_0000000141E073DC)
    {
        fX *= fScale;
        fY *= fScale * 2.0f;
        fZ *= fScale;
    }

    if (!pSound->nFlags)
    {
        float fMin = GetRange_14016F900(pDesc->nSoundId)->fMin;
        float fMax = GetRange_14016F900(pDesc->nSoundId)->fMax;
        float fDistance = sqrtf(pDesc->vPos.fX * pDesc->vPos.fX + pDesc->vPos.fY * pDesc->vPos.fY);
        if (fDistance > fMin)
            nLevel = (int)((fMax - fDistance) * (float)nLevel / (fMax - fMin));

        float fLength = sqrtf(fX * fX + fY * fY + fZ * fZ);
        if (fLength > 100.0f)
            fLength = 100.0f;
        float fDecibels = 0.0f;
        if (fLength >= 2.0f)
            fDecibels = logf(fLength * 0.5f) / 0.693147182f * 6.0f / 20.0f;   // log2(length / 2) * 6 dB, in bels
        int nAttenuation = Clamp255_14016F900((int)(255.0f / powf(10.0f, fDecibels)));
        int nPan = Clamp255_14016F900((int)(fX * 127.0f / (fScale * 400.0f) + 128.0f));

        Channel_14016F900* pChannel = pSound->pChannel;
        if (pChannel)
            SetChannelFloat_14016F900(pChannel, &pChannel->fPan, (float)nPan / 255.0f);
        nLevel = nAttenuation * nLevel / 255;
    }

    if (pSound->nFlags & 2)
        sub_00000001405DE430(pSound, fX, fY, fZ);

    float fPitch = pDesc->fPitch;
    Channel_14016F900* pChannel = pSound->pChannel;
    if (pChannel)
        SetChannelFloat_14016F900(pChannel, &pChannel->fPitch, fPitch);
    sub_00000001405DE340(pSound, nLevel);

    pSound->vPos = pDesc->vPos;
    pSound->nVolume = nVolume;
    pSound->fPitch = pDesc->fPitch;
}
