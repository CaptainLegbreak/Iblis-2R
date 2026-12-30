// Client sound: applies a sound record's settings to a playing channel: two scaled values, the category scale, a volume
// rolled in the record's range (also written to *pVolume when given) and a pitch percent rolled in its range, 100 if none.

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Channel_1405DE340
{
    _RTL_SRWLOCK tLock;                     // 0x00
    char aUnk08[0x4C - 0x08];
    float fFalloff;                         // 0x4C
    float fRange;                           // 0x50
    float fScale;                           // 0x54
    char aUnk58[0x65 - 0x58];
    bool bChanged;                          // 0x65
};

struct Handle_1405DE340
{
    Channel_1405DE340* pChannel;            // 0x00
};

#pragma pack(push, 1)
struct SoundRecord_140170FF0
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

struct Shared_1405DE3D0;

float sub_000000014009B960(int nIndex);   // 0x000000014009B960
int sub_000000014016E620(int nRange);   // 0x000000014016E620
void sub_00000001405DE340(Handle_1405DE340* pHandle, int nLevel);   // 0x00000001405DE340
void sub_00000001405DE3D0(Shared_1405DE3D0** ppShared, int nPercent);   // 0x00000001405DE3D0

inline void SetRange(Handle_1405DE340* pHandle, float fValue)
{
    Channel_1405DE340* pChannel = pHandle->pChannel;
    if (!pChannel)
        return;
    AcquireSRWLockExclusive(&pChannel->tLock);
    bool bChanged = pChannel->bChanged || pChannel->fRange != fValue;
    pChannel->fRange = fValue;
    pChannel->bChanged = bChanged;
    ReleaseSRWLockExclusive(&pChannel->tLock);
}

inline void SetFalloff(Handle_1405DE340* pHandle, float fValue)
{
    Channel_1405DE340* pChannel = pHandle->pChannel;
    if (!pChannel)
        return;
    AcquireSRWLockExclusive(&pChannel->tLock);
    bool bChanged = pChannel->bChanged || pChannel->fFalloff != fValue;
    pChannel->fFalloff = fValue;
    pChannel->bChanged = bChanged;
    ReleaseSRWLockExclusive(&pChannel->tLock);
}

inline void SetScale(Handle_1405DE340* pHandle, float fValue)
{
    Channel_1405DE340* pChannel = pHandle->pChannel;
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
    return nMin + sub_000000014016E620(nMax - nMin + 1);
}

// 0x0000000140170FF0
void sub_0000000140170FF0(Handle_1405DE340* pHandle, SoundRecord_140170FF0* pRecord, int nCategory, int* pVolume)
{
    int nVolume = 0;
    if (!pVolume)
        pVolume = &nVolume;
    int nPitch = 0;
    int* pPitch = nullptr;   // no caller asks for the pitch: the link put null in place of the argument
    if (!pPitch)
        pPitch = &nPitch;

    SetRange(pHandle, (float)pRecord->nRange / 100.0f);
    SetFalloff(pHandle, (float)pRecord->nFalloff);
    SetScale(pHandle, sub_000000014009B960(nCategory));

    *pVolume = RollRange(pRecord->nVolMin, pRecord->nVolMax);
    sub_00000001405DE340(pHandle, *pVolume);

    *pPitch = 100;
    if (pRecord->nPitchMin && pRecord->nPitchMax)
        *pPitch = RollRange(pRecord->nPitchMin, pRecord->nPitchMax);
    sub_00000001405DE3D0((Shared_1405DE3D0**)pHandle, *pPitch);
}
