struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Channel_1405DE340
{
    _RTL_SRWLOCK tLock;                     // 0x00
    char aUnk08[0x1C];
    float fVolume;                          // 0x24
    char aUnk28[0x20];
    float fAttenuation;                     // 0x48
    char aUnk4C[0x19];
    bool bChanged;                          // 0x65
};

struct Handle_1405DE340
{
    Channel_1405DE340* pChannel;            // 0x00
};

// Sets the channel's volume from a 0..255 level, scaled down by its attenuation, and marks it changed when it differs.
// 0x00000001405DE340
void sub_00000001405DE340(Handle_1405DE340* pHandle, int nLevel)
{
    Channel_1405DE340* pChannel = pHandle->pChannel;
    if (!pChannel)
        return;
    AcquireSRWLockExclusive(&pChannel->tLock);
    float fVolume = (float)(int)((1.0 - pChannel->fAttenuation) * (float)nLevel) / 255.0f;
    pChannel->bChanged = pChannel->bChanged || pChannel->fVolume != fVolume;
    pChannel->fVolume = fVolume;
    ReleaseSRWLockExclusive(&pChannel->tLock);
}
