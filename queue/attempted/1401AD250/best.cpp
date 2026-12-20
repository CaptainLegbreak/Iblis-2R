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
struct SoundsTxt_1401AD250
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

struct Tables_1401AD250
{
    char aUnk000[0x518];
    SoundsTxt_1401AD250* pSounds;               // 0x518
    int nSounds;                                // 0x520
};

extern Tables_1401AD250* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A

struct Range_1401AD250
{
    float fMin;
    float fMax;
};

extern Range_1401AD250* g_0000000141E28F60;          // 0x0000000141E28F60
extern unsigned long long g_0000000141E28F68;        // 0x0000000141E28F68
extern float g_0000000141E28F3C;                     // 0x0000000141E28F3C
extern int g_0000000141EF669C;                       // 0x0000000141EF669C
extern int g_000000014198C3CC;                       // 0x000000014198C3CC
extern int g_000000014198C6BC;                       // 0x000000014198C6BC

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_0000000140170370();   // 0x0000000140170370
int sub_0000000140823E40(void* pSetting);   // 0x0000000140823E40
bool sub_00000001401ABF00(int nId);   // 0x00000001401ABF00

struct Channel_1401AD250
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

struct Vector_1401AD250
{
    float fX;
    float fY;
    float fZ;
};

struct SoundDesc_1401AD250
{
    char aUnk00[0x04];
    int nSoundId;                               // 0x04
    char aUnk08[0x0C];
    Vector_1401AD250 vPos;                      // 0x14
    char aUnk20[0x04];
    int nVolume;                                // 0x24
    float fPitch;                               // 0x28
};

#pragma pack(push, 4)
struct Sound_1401AD250
{
    Channel_1401AD250* pChannel;                // 0x00
    char aUnk08[0x08];
    int nFlags;                                 // 0x10
    SoundDesc_1401AD250* pDesc;                 // 0x14
    Vector_1401AD250 vPos;                      // 0x1C
    int nVolume;                                // 0x28
    int nScale;                                 // 0x2C
    float fPitch;                               // 0x30
};
#pragma pack(pop)

void sub_000000014064DD50(Sound_1401AD250* pSound, float fX, float fY, float fZ);   // 0x000000014064DD50
void sub_000000014064DC60(Sound_1401AD250* pSound, int nLevel);   // 0x000000014064DC60

static __forceinline SoundsTxt_1401AD250* GetSoundsTxt_1401AD250(int nId)
{
    Tables_1401AD250* pTables = g_0000000141E14C70;
    int nSounds = pTables->nSounds;
    if (!nSounds || nId < 0 || nId >= nSounds)
        return nullptr;
    SoundsTxt_1401AD250* pRecord = &pTables->pSounds[nId];
    if (g_0000000141D6826A)
    {
        int nAlternateId = pRecord->nAlternateId;
        if (nAlternateId > 0 && nAlternateId < nSounds)
            pRecord = &pTables->pSounds[nAlternateId];
    }
    return pRecord;
}

static __forceinline Range_1401AD250* GetRange_1401AD250(int nId)
{
    SoundsTxt_1401AD250* pRecord = GetSoundsTxt_1401AD250(nId);
    int nRange = 1;
    if (pRecord && pRecord->nRange >= 0 && (unsigned long long)pRecord->nRange < g_0000000141E28F68)
        nRange = pRecord->nRange;
    return &g_0000000141E28F60[nRange];
}

static __forceinline void SetChannelFloat_1401AD250(Channel_1401AD250* pChannel, float* pValue, float fValue)
{
    AcquireSRWLockExclusive(&pChannel->tLock);
    bool bChanged = pChannel->bChanged || *pValue != fValue;
    *pValue = fValue;
    pChannel->bChanged = bChanged;
    ReleaseSRWLockExclusive(&pChannel->tLock);
}

static __forceinline int Clamp255_1401AD250(int n)
{
    if (n < 0)
        n = 0;
    return n < 255 ? n : 255;
}

// 0x00000001401AD250
void sub_00000001401AD250(Sound_1401AD250* pSound, bool bForce)
{
    SoundDesc_1401AD250* pDesc = pSound->pDesc;
    D2_ASSERT(pDesc);

    SoundsTxt_1401AD250* pRecord = GetSoundsTxt_1401AD250(pDesc->nSoundId);
    int nVolume = pDesc->nVolume;
    if (pRecord->nFlags2 & 8)
        nVolume = nVolume * sub_0000000140823E40(sub_0000000140170370()) / 100;

    if (g_000000014198C3CC != 100 && !sub_00000001401ABF00(pDesc->nSoundId))
    {
        SoundsTxt_1401AD250* pCheck = GetSoundsTxt_1401AD250(pDesc->nSoundId);
        if (!pCheck || !(pCheck->nFlags & 4))
        {
            pCheck = GetSoundsTxt_1401AD250(pDesc->nSoundId);
            if (!pCheck || !(pCheck->nFlags & 0x10))
                nVolume = nVolume * g_000000014198C3CC / 100;
        }
    }

    if (g_000000014198C6BC != 100 && !(pRecord->nFlags2 & 4))
        nVolume = nVolume * g_000000014198C6BC / 100;

    if (!bForce && nVolume == pSound->nVolume && pDesc->fPitch == pSound->fPitch)
    {
        int nCurrent;
        Channel_1401AD250* pChannel = pSound->pChannel;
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
        if (nCurrent == nVolume && !memcmp(&pDesc->vPos, &pSound->vPos, sizeof(Vector_1401AD250)))
            return;
    }

    float fX = pDesc->vPos.fX;
    float fY = pDesc->vPos.fY;
    float fZ = pDesc->vPos.fZ;
    float fScale = g_0000000141E28F3C;
    int nLevel = nVolume * pSound->nScale / 255;
    if (!g_0000000141EF669C)
    {
        fX *= fScale;
        fY *= fScale * 2.0f;
        fZ *= fScale;
    }

    if (!pSound->nFlags)
    {
        float fMin = GetRange_1401AD250(pDesc->nSoundId)->fMin;
        float fMax = GetRange_1401AD250(pDesc->nSoundId)->fMax;
        float fDistance = sqrtf(pDesc->vPos.fX * pDesc->vPos.fX + pDesc->vPos.fY * pDesc->vPos.fY);
        if (fDistance > fMin)
            nLevel = (int)((fMax - fDistance) * (float)nLevel / (fMax - fMin));

        float fLength = sqrtf(fX * fX + fY * fY + fZ * fZ);
        if (fLength > 100.0f)
            fLength = 100.0f;
        float fDecibels = 0.0f;
        if (fLength >= 2.0f)
            fDecibels = logf(fLength * 0.5f) / 0.693147182f * 6.0f / 20.0f;   // log2(length / 2) * 6 dB, in bels
        int nAttenuation = Clamp255_1401AD250((int)(255.0f / powf(10.0f, fDecibels)));
        int nPan = Clamp255_1401AD250((int)(fX * 127.0f / (fScale * 400.0f) + 128.0f));

        Channel_1401AD250* pChannel = pSound->pChannel;
        if (pChannel)
            SetChannelFloat_1401AD250(pChannel, &pChannel->fPan, (float)nPan / 255.0f);
        nLevel = nAttenuation * nLevel / 255;
    }

    if (pSound->nFlags & 2)
        sub_000000014064DD50(pSound, fX, fY, fZ);

    float fPitch = pDesc->fPitch;
    Channel_1401AD250* pChannel = pSound->pChannel;
    if (pChannel)
        SetChannelFloat_1401AD250(pChannel, &pChannel->fPitch, fPitch);
    sub_000000014064DC60(pSound, nLevel);

    pSound->vPos = pDesc->vPos;
    pSound->nVolume = nVolume;
    pSound->fPitch = pDesc->fPitch;
}
