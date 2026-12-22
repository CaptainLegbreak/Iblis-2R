extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs this caller compares the returned type with the widget's type chain

struct PendingName_140CF4350
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    int Compare(const char* pOther, unsigned long long nOther) const
    {
        const unsigned long long nMine = nSize;
        unsigned long long nCount = nOther >= nMine ? nMine : nOther;
        if (nCount)
        {
            int nResult = memcmp(pData, pOther, nCount);
            if (nResult)
                return nResult;
        }
        return (int)nMine - (int)nOther;
    }
    bool operator==(const char* pOther) const
    {
        unsigned long long nLength = 0;
        if (*pOther)
        {
            nLength = (unsigned long long)-1;
            do
                ++nLength;
            while (pOther[nLength]);
        }
        return Compare(pOther, nLength) == 0;
    }
};
extern PendingName_140CF4350 g_0000000141D22E20;   // 0x0000000141D22E20
// iblis: differs it is a string object (text pointer, then its length at +8), read here through both fields

struct Message_140CF3880
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    const char* pData;                      // 0x10
    bool bSet;                              // 0x18

    const char* GetString() const { return pData && bSet ? pData : nullptr; }
};

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_000000014014D5A0* GetType();
};
struct Tabs_140CF3880 : Widget
{
    char unk0x008[0x558 - 0x8];
    int nTabs;                              // 0x558
    char unk0x55C[0xB50 - 0x55C];
    Message_140CF3880 aMessages[1];         // 0xB50
};
struct D2Object140D33A80Strc;
void* UI_FindDescendantByName(D2Object140D33A80Strc*, const char*);   // 0x0000000140667550
void sub_000000014066A700(Widget* pWidget, int nTab, int nFlags);   // 0x000000014066A700
struct Panel_140CF3200;
void sub_0000000140CF3200(Panel_140CF3200* pPanel, bool bForce);   // 0x0000000140CF3200

__forceinline bool IsA_140CF3880(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// Selects the options tab whose "check changes" message names the pending settings page, then refreshes the panel
// (forced when nothing is pending).
// 0x0000000140CF3880
void sub_0000000140CF3880(Panel_140CF3200* pPanel)
{
    Tabs_140CF3880* pTabs = (Tabs_140CF3880*)UI_FindDescendantByName((D2Object140D33A80Strc*)pPanel, "OptionsTabs");
    if (pTabs && IsA_140CF3880(pTabs, sub_0000000140668440()))
    {
        long long nTabs = pTabs->nTabs;
        int nTab = 0;
        if (nTabs > 0)
        {
            unsigned long long nTarget = sub_00000001400649B0("ettingsPanelMessage", 0xaf640e4c86024182ull);
            for (long long i = 0; i < nTabs; ++nTab, ++i)
            {
                Message_140CF3880& tMessage = pTabs->aMessages[i];
                if (tMessage.nTarget == nTarget
                    && tMessage.nAction == sub_00000001400649B0("heckChanges", 0xaf63fe4c86022652ull)
                    && g_0000000141D22E20 == tMessage.GetString())
                {
                    sub_000000014066A700(pTabs, nTab, 0);
                    break;
                }
            }
        }
    }
    sub_0000000140CF3200(pPanel, g_0000000141D22E20.nSize == 0);
}
