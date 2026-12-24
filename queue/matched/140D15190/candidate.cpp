// Fires the sync-point callbacks a playing sound has passed since the last update.
struct SyncPoint_140D13FF0
{
    SyncPoint_140D13FF0* pNext;             // 0x00
    SyncPoint_140D13FF0* pPrev;             // 0x08
    char pad10[0x20];                       // 0x10
    unsigned int nOffset;                   // 0x30
    unsigned short wSubSound;               // 0x34
    unsigned short wIndex;                  // 0x36
};

struct Sound_140D13FF0
{
    char pad00[0xB0];                       // 0x00
    void* pSubSounds;                       // 0xB0
    char padB8[0x10];                       // 0xB8
    int nSubSound;                          // 0xC8
    char padCC[0x14];                       // 0xCC
    Sound_140D13FF0* pParent;               // 0xE0
    char padE8[0xAC];                       // 0xE8
    int nSyncPoints;                        // 0x194
    char pad198[0x8];                       // 0x198
    SyncPoint_140D13FF0* pHead;             // 0x1A0
    SyncPoint_140D13FF0* pTail;             // 0x1A8
};

struct Channel_140D13FF0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25();
    virtual int GetPosition(unsigned int* pPosition, int nTimeUnit);

    char pad08[0x30];                       // 0x08
    Sound_140D13FF0* pSound;                // 0x38
};

typedef void (*SyncCallback_140D13FF0)(int nId, int nType, unsigned int nIndex, void* pData);

struct Playback_140D13FF0
{
    char pad00[0x90];                       // 0x00
    Channel_140D13FF0* pChannel;            // 0x90
    char pad98[0x78];                       // 0x98
    int nId;                                // 0x110
    char pad114[0x14];                      // 0x114
    SyncPoint_140D13FF0* pCurrent;          // 0x128
    unsigned int nLastPosition;             // 0x130
    char pad134[0x64];                      // 0x134
    float fSpeed;                           // 0x198
    char pad19C[0xFC];                      // 0x19C
    SyncCallback_140D13FF0 pfnSyncCallback; // 0x298

    bool HasPassed(unsigned int nPosition) const
    {
        if (fSpeed > 0.0f && nPosition > pCurrent->nOffset)
            return true;
        if (fSpeed < 0.0f && nPosition < pCurrent->nOffset)
            return true;
        return false;
    }

    int UpdateSyncPoints(bool bSeek);   // 0x0000000140D13FF0
};

// One of a playback's channels: it applies a new speed and holds the allowed range.
struct SpeedChannel_140D15190
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual int SetSpeed(float fSpeed);
    char pad08[0x64];                           // 0x08
    float fMaxSpeed;                            // 0x6C
    float fMinSpeed;                            // 0x70
};

struct SpeedPlayback_140D15190
{
    char pad00[0x88];                           // 0x00
    int nChannels;                              // 0x88
    char pad8C[0x4];                            // 0x8C
    SpeedChannel_140D15190* apChannels[0x12];   // 0x90
    char pad120[0x78];                          // 0x120
    float fSpeed;                               // 0x198

    int SetSpeed(float fSpeed);
};

// Clamps the new speed to the first channel's range, applies it to every channel (keeping the first error), and when
// the direction flips and sync points are tracked, re-reads them as after a seek.
// 0x0000000140D15190
int SpeedPlayback_140D15190::SetSpeed(float fNewSpeed)
{
    float fOldSpeed = fSpeed;
    SpeedChannel_140D15190** ppChannel = apChannels;
    int nResult = 0;
    if (!*ppChannel)
        return 0x24;
    float fLimited = (*ppChannel)->fMinSpeed > fNewSpeed ? (*ppChannel)->fMinSpeed : fNewSpeed;
    fSpeed = (*ppChannel)->fMaxSpeed < fLimited ? (*ppChannel)->fMaxSpeed : fLimited;
    for (int i = 0; i < nChannels; ++i)
    {
        int nChannelResult = (*ppChannel)->SetSpeed(fSpeed);
        if (!nResult)
            nResult = nChannelResult;
        ++ppChannel;
    }
    if (((Playback_140D13FF0*)this)->pCurrent)
    {
        if ((fOldSpeed < 0.0f && fSpeed > 0.0f) || (fOldSpeed > 0.0f && fSpeed < 0.0f))
            ((Playback_140D13FF0*)this)->UpdateSyncPoints(true);
    }
    return nResult;
}
