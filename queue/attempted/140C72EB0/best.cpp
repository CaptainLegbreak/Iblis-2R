extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct EnumType_0000000140122310
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_0000000140122310* pBase;           // 0x10
};
EnumType_0000000140122310* sub_00000001405F8B00();   // 0x00000001405F8B00
// iblis: differs this caller compares the returned type with the widget's type chain

struct PendingName_140C73670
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
extern PendingName_140C73670 g_0000000141C33C00;   // 0x0000000141C33C00
// iblis: differs it is a string object (text pointer, then its length at +8), read here through both fields

struct Message_140C72EB0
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
    virtual EnumType_0000000140122310* GetType();
};
struct Tabs_140C72EB0 : Widget
{
    char unk0x008[0x558 - 0x8];
    int nTabs;                              // 0x558
    char unk0x55C[0xB50 - 0x55C];
    Message_140C72EB0 aMessages[1];         // 0xB50
};
struct D2Object140CB0CD0Strc;
void* UI_FindDescendantByName(D2Object140CB0CD0Strc*, const char*);   // 0x00000001405F7C10
void sub_00000001405FADC0(Widget* pWidget, int nTab, int nFlags);   // 0x00000001405FADC0
struct Panel_140C72830;
void sub_0000000140C72830(Panel_140C72830* pPanel, bool bForce);   // 0x0000000140C72830

__forceinline bool IsA_140C72EB0(Widget* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// Selects the options tab whose "check changes" message names the pending settings page, then refreshes the panel
// (forced when nothing is pending).
// 0x0000000140C72EB0
void sub_0000000140C72EB0(Panel_140C72830* pPanel)
{
    Tabs_140C72EB0* pTabs = (Tabs_140C72EB0*)UI_FindDescendantByName((D2Object140CB0CD0Strc*)pPanel, "OptionsTabs");
    if (pTabs && IsA_140C72EB0(pTabs, sub_00000001405F8B00()))
    {
        long long nTabs = pTabs->nTabs;
        int nTab = 0;
        if (nTabs > 0)
        {
            unsigned long long nTarget = sub_000000014005FAB0("ettingsPanelMessage", 0xaf640e4c86024182ull);
            for (long long i = 0; i < nTabs; ++nTab, ++i)
            {
                Message_140C72EB0& tMessage = pTabs->aMessages[i];
                if (tMessage.nTarget == nTarget
                    && tMessage.nAction == sub_000000014005FAB0("heckChanges", 0xaf63fe4c86022652ull)
                    && g_0000000141C33C00 == tMessage.GetString())
                {
                    sub_00000001405FADC0(pTabs, nTab, 0);
                    break;
                }
            }
        }
    }
    sub_0000000140C72830(pPanel, g_0000000141C33C00.nSize == 0);
}
