struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
struct HashedName
{
    unsigned long long nHash;               // 0x00

    __forceinline HashedName(const char* szName) : nHash(sub_000000014005FAB0(szName, 0xCBF29CE484222325ull)) {}
};
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
// A message to a panel: the panel's name, the message's name and its data.
struct MessageData
{
    unsigned long long nPanel;              // 0x00
    unsigned long long nMessage;            // 0x08
    void* pData;                            // 0x10
    bool bDefault;                          // 0x18

    __forceinline MessageData() : nPanel(0), nMessage(0), pData(nullptr), bDefault(true) {}
    template <class T>
    __forceinline MessageData(HashedName tPanel, HashedName tMessage, const T& tData) : pData(nullptr)
    {
        nPanel = tPanel.nHash;
        nMessage = tMessage.nHash;
        bDefault = false;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this), &tData, sizeof(T));
    }
};
struct Message : MessageData
{
    __forceinline Message(HashedName tPanel, HashedName tMessage)
    {
        nPanel = tPanel.nHash;
        nMessage = tMessage.nHash;
    }
    template <class T>
    __forceinline const Message& Set(const T& tData)
    {
        bDefault = false;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this), &tData, sizeof(T));
        return *this;
    }
    __forceinline Message() {}
    template <class T>
    __forceinline Message(HashedName tPanel, HashedName tMessage, const T& tData) : MessageData(tPanel, tMessage, tData) {}
    __forceinline ~Message() { Free(pData); }
    static __forceinline void Free(void* pMemory)
    {
        if (pMemory)
            (&g_0000000141998D18)->Free(pMemory);
    }
    // Takes over what a message without an owner has.
    __forceinline void Take(const MessageData& tOther)
    {
        // the two names are copied as the pair of hashes they are
        for (int i = 0; i < 2; ++i)
            (&nPanel)[i] = (&tOther.nPanel)[i];
        void* const pOld = pData;
        pData = tOther.pData;
        Free(pOld);
        bDefault = tOther.bDefault;
    }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(const Message& tMessage);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
__forceinline const char* Localize(StringView_1401A9400& tName, const char* szName, unsigned long long nLength)
{
    tName.pData = szName;
    tName.nSize = nLength;
    return static_cast<const char*>(sub_0000000140477D70(&tName));
}
void sub_00000001405E7040(const char* szText, const char* szYes, const char* szNo, const Message& tYes, const Message& tNo, bool bFlag);   // 0x00000001405E7040

struct EnumType_0000000140122310
{
    char unk0x00[0x10];
    EnumType_0000000140122310* pBase;       // 0x10
};
EnumType_0000000140122310* sub_0000000140622DC0();   // 0x0000000140622DC0
class Widget
{
public:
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
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
struct ConfirmationModal : Widget
{
    char unk0x008[0x180 - 0x08];
    Message m_cancelMessage;                // 0x180
};
__forceinline ConfirmationModal* FindConfirmationModal()
{
    if (Widget* pWidget = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, "ConfirmationModal") : nullptr)
    {
        EnumType_0000000140122310* const pWanted = sub_0000000140622DC0();
        for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
                return static_cast<ConfirmationModal*>(pWidget);
        }
    }
    return nullptr;
}
__forceinline void SendMessage(const Message& tMessage)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(tMessage);
}

struct UseSkillPoint
{
    int nStat;                              // 0x00
    int nMode;                              // 0x04
};
struct CharacterStatLevelUpButtonWidget
{
    char unk0x000[0xA88];
    int m_stat;                             // 0xA88

    void ConfirmAssignAll();
};

// Asks whether all stat points are to go to this button's stat, and tells the panel that the question is open.
// 0x0000000140C695F0
void CharacterStatLevelUpButtonWidget::ConfirmAssignAll()
{
    {
        const UseSkillPoint tPoint = { m_stat, 1 };
        const Message tNoMessage;
        const Message tYesMessage("CharacterStatsPanelMessage", "UseSkillPoint", tPoint);
        StringView_1401A9400 tName;
        const char* const szNo = Localize(tName, "strNo", 5);
        const char* const szYes = Localize(tName, "strYes", 6);
        const char* const szText = Localize(tName, "AssignAllStatPointsConfirmation", 31);
        sub_00000001405E7040(szText, szYes, szNo, tYesMessage, tNoMessage, true);
    }
    if (ConfirmationModal* pModal = FindConfirmationModal())
    {
        pModal->m_cancelMessage.Take(MessageData("CharacterStatsPanelMessage", "SetIsConfirmingStatAssignment", false));
        Message tMessage("CharacterStatsPanelMessage", "SetIsConfirmingStatAssignment");
        tMessage.Set(true);
        SendMessage(tMessage);
    }
}
