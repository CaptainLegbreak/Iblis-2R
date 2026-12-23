// Client sound: applies a sound record's settings to a playing channel: two scaled values, the category scale, a volume
// rolled in the record's range (also written to *pVolume when given) and a pitch percent rolled in its range, 100 if none.

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Channel_14064DC60
{
    _RTL_SRWLOCK tLock;                     // 0x00
    char aUnk08[0x4C - 0x08];
    float fFalloff;                         // 0x4C
    float fRange;                           // 0x50
    float fScale;                           // 0x54
    char aUnk58[0x65 - 0x58];
    bool bChanged;                          // 0x65
};

struct Handle_14064DC60
{
    Channel_14064DC60* pChannel;            // 0x00
};

#pragma pack(push, 1)
struct SoundRecord_1401AE940
{
    char aUnk00[0xB5];
    unsigned char nVolMin;                  // 0xB5
    unsigned char nVolMax;                  // 0xB6
    unsigned short nPitchMin;               // 0xB7
    unsigned short nPitchMax;               // 0xB9
    char aUnkBB[0xC3 - 0xBB];
    unsigned short nRange;                  // 0xC3
    unsigned short nFalloff;                // 0xC5
};
#pragma pack(pop)

struct Shared_14064DCF0;

float sub_00000001400AC6E0(int nIndex);   // 0x00000001400AC6E0
int sub_00000001401ABF70(int nRange);   // 0x00000001401ABF70
void sub_000000014064DC60(Handle_14064DC60* pHandle, int nLevel);   // 0x000000014064DC60
void sub_000000014064DCF0(Shared_14064DCF0** ppShared, int nPercent);   // 0x000000014064DCF0

inline void SetRange(Handle_14064DC60* pHandle, float fValue)
{
    Channel_14064DC60* pChannel = pHandle->pChannel;
    if (!pChannel)
        return;
    AcquireSRWLockExclusive(&pChannel->tLock);
    bool bChanged = pChannel->bChanged || pChannel->fRange != fValue;
    pChannel->fRange = fValue;
    pChannel->bChanged = bChanged;
    ReleaseSRWLockExclusive(&pChannel->tLock);
}

inline void SetFalloff(Handle_14064DC60* pHandle, float fValue)
{
    Channel_14064DC60* pChannel = pHandle->pChannel;
    if (!pChannel)
        return;
    AcquireSRWLockExclusive(&pChannel->tLock);
    bool bChanged = pChannel->bChanged || pChannel->fFalloff != fValue;
    pChannel->fFalloff = fValue;
    pChannel->bChanged = bChanged;
    ReleaseSRWLockExclusive(&pChannel->tLock);
}

inline void SetScale(Handle_14064DC60* pHandle, float fValue)
{
    Channel_14064DC60* pChannel = pHandle->pChannel;
    if (!pChannel)
        return;
    AcquireSRWLockExclusive(&pChannel->tLock);
    bool bChanged = pChannel->bChanged || pChannel->fScale != fValue;
    pChannel->fScale = fValue;
    pChannel->bChanged = bChanged;
    ReleaseSRWLockExclusive(&pChannel->tLock);
}

inline int RollRange(int nMin, int nMax)
{
    return nMin + sub_00000001401ABF70(nMax - nMin + 1);
}

// 0x00000001401AE940
void sub_00000001401AE940(Handle_14064DC60* pHandle, SoundRecord_1401AE940* pRecord, int nCategory, int* pVolume)
{
    int nVolume;
    if (!pVolume)
        pVolume = &nVolume;

    SetRange(pHandle, (float)pRecord->nRange / 100.0f);
    SetFalloff(pHandle, (float)pRecord->nFalloff);
    SetScale(pHandle, sub_00000001400AC6E0(nCategory));

    *pVolume = RollRange(pRecord->nVolMin, pRecord->nVolMax);
    sub_000000014064DC60(pHandle, *pVolume);

    int nPitch = 100;
    if (pRecord->nPitchMin && pRecord->nPitchMax)
    {
        nPitch = RollRange(pRecord->nPitchMin, pRecord->nPitchMax);
    }
    sub_000000014064DCF0((Shared_14064DCF0**)pHandle, nPitch);
}
