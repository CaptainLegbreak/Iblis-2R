// Selects a tab (or none, -1): one that is disabled is skipped in the direction of travel. Then the sound, the panel's
// "selection changed" message and the tab's own message.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530

struct Message_140690FC0
{
    unsigned long long nAction;             // 0x00
    unsigned long long nTarget;             // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18

    bool IsSet() const { return nAction != 0 && nTarget != 0; }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Post(Message_140690FC0* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Post(Message_140690FC0* pMessage)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Post(pMessage);
}

struct Tabs_14066A700
{
    char unk0x000[0x558];
    int nCount;                             // 0x558
    char unk0x55C[0xB30 - 0x55C];
    Message_140690FC0 tOnSelect;            // 0xB30
    Message_140690FC0 aOnTab[8];            // 0xB50
    int nSound;                             // 0xC50
    char unk0xC54[0xDC4 - 0xC54];
    int nSelected;                          // 0xDC4
    char unk0xDC8[0xE88 - 0xDC8];
    bool aDisabled[8];                      // 0xE88
};

inline int FindTab(Tabs_14066A700* pTabs, int nTab, int nOld)
{
    if (!pTabs->aDisabled[nTab])
        return nTab;
    const int nCount = pTabs->nCount;
    for (int i = 1; i < nCount; ++i)
    {
        int nStep = i;
        if (nOld >= nTab)
            nStep = -i;
        int nNext = (nTab + nStep) % nCount;
        if (nNext < 0)
            nNext += nCount;
        if (!pTabs->aDisabled[nNext])
            return nNext;
    }
    return nTab;
}

// 0x000000014066A700
void sub_000000014066A700(Tabs_14066A700* pTabs, int nTab, bool bSound)
{
    const int nOld = pTabs->nSelected;
    if (nTab != -1)
    {
        if (nOld == nTab && !pTabs->aDisabled[nOld])
            return;
        nTab = FindTab(pTabs, nTab, nOld);
    }
    pTabs->nSelected = nTab;
    if (nTab == nOld)
        return;
    if (bSound)
        sub_000000014010F530(pTabs->nSound, nullptr, nullptr, nullptr, false);
    if (pTabs->tOnSelect.IsSet())
    {
        pTabs->tOnSelect.bFlag = false;
        sub_00000001406577E0((Buffer_1406577E0*)&pTabs->tOnSelect, &pTabs->nSelected, sizeof(int));
        Post(&pTabs->tOnSelect);
    }
    if (pTabs->nSelected != -1)
    {
        Message_140690FC0* pMessage = &pTabs->aOnTab[pTabs->nSelected];
        if (pMessage->IsSet())
            Post(pMessage);
    }
}
