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

    int UpdateSyncPoints(bool bSeek);
};

// 0x0000000140D13FF0
int Playback_140D13FF0::UpdateSyncPoints(bool bSeek)
{
    Sound_140D13FF0* pSound = pChannel->pSound;
    if (!pSound)
        return 0;

    if (pSound->pParent)
        pSound = pSound->pParent;

    if (pSound->pHead && pSound->nSyncPoints && !pCurrent)
        pCurrent = pSound->pHead->pNext;

    if (!pCurrent)
        return 0;

    unsigned int nPosition;
    if (pChannel && pChannel->GetPosition(&nPosition, 2) == 0)
    {
        if (bSeek)
        {
            if (fSpeed > 0.0f)
                pCurrent = pSound->pHead->pNext;
            else
                pCurrent = pSound->pTail->pPrev;

            while (HasPassed(nPosition))
            {
                if (fSpeed > 0.0f)
                {
                    SyncPoint_140D13FF0* pPoint = pCurrent;
                    if (pPoint->nOffset >= nPosition)
                        break;
                    pCurrent = pPoint->pNext;
                    if (pCurrent == pSound->pTail)
                        break;
                }
                else
                {
                    SyncPoint_140D13FF0* pPoint = pCurrent;
                    if (pPoint->nOffset <= nPosition)
                        break;
                    pCurrent = pPoint->pPrev;
                    if (pCurrent == pSound->pHead)
                        break;
                }
            }
        }
        else
        {
            bool bWrapped = false;
            if ((fSpeed > 0.0f && nPosition < nLastPosition) || (fSpeed < 0.0f && nPosition > nLastPosition))
                bWrapped = true;

            while (HasPassed(nPosition) || bWrapped)
            {
                SyncPoint_140D13FF0* pPoint = pCurrent;
                if (fSpeed > 0.0f)
                {
                    if (pPoint != pSound->pTail)
                    {
                        SyncPoint_140D13FF0* pNext = pPoint->pNext;
                        if ((!pSound->pSubSounds || pPoint->wSubSound == pSound->nSubSound) && pfnSyncCallback)
                            pfnSyncCallback(nId, 2, pPoint->wIndex, nullptr);
                        pCurrent = pNext;
                        pPoint = pNext;
                    }
                    if (bWrapped && pPoint == pSound->pTail)
                    {
                        bWrapped = false;
                        pCurrent = pSound->pHead->pNext;
                    }
                }
                else
                {
                    if (pPoint != pSound->pHead)
                    {
                        SyncPoint_140D13FF0* pPrev = pPoint->pPrev;
                        if ((!pSound->pSubSounds || pPoint->wSubSound == pSound->nSubSound) && pfnSyncCallback)
                            pfnSyncCallback(nId, 2, pPoint->wIndex, nullptr);
                        pCurrent = pPrev;
                        pPoint = pPrev;
                    }
                    if (bWrapped && pPoint == pSound->pHead)
                    {
                        bWrapped = false;
                        pCurrent = pSound->pTail->pPrev;
                    }
                }
            }
        }
    }

    nLastPosition = nPosition;
    return 0;
}
