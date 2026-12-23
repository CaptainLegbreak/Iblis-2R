// iblis: std:c++17
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

inline unsigned long long TextLength(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// A string; the top bit of its capacity marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
String_140035890* sub_000000014005EE10(String_140035890* pString, const char* pFormat, ...);   // 0x000000014005EE10

// A string with its first N bytes in place.
template <unsigned long long N>
struct FixedString
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[N];                        // 0x18

    __forceinline FixedString() : pData(aBuffer), nSize(0), nCapacity(N - 1), bNotOwned(1) { pData[0] = '\0'; }
    __forceinline explicit FixedString(const char* szText) : pData(aBuffer), nSize(0), nCapacity(N - 1), bNotOwned(1)
    {
        pData[0] = '\0';
        sub_0000000140069E00(this, szText, TextLength(szText));
    }
    FixedString(const FixedString& tOther);
    __forceinline ~FixedString()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct GameParams_1404EC460
{
    unsigned int nQuestLevel;               // 0x00
    int nDifficulty;                        // 0x04
    int nMaxLevel;                          // 0x08
    int nMaxPlayers;                        // 0x0C
    int nMode;                              // 0x10
    char szName[61];                        // 0x14
    char szPassword[61];                    // 0x51
    bool bTerrorZones;                      // 0x8E

    GameParams_1404EC460(const GameParams_1404EC460& tOther);
};

struct Widget
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Update();                  // 0x10
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void SetEnabled(bool bEnabled);   // 0x48
    virtual void SetVisible(bool bVisible);   // 0x50
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SetActive(bool bActive);   // 0xB8
    char unk0x08[0x48];
    bool bVisible;                          // 0x50
    char unk0x51[0x07];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    __forceinline void UpdateChildren()
    {
        if (bVisible)
        {
            for (Widget **ppChild = ppChildren, **ppEnd = ppChildren + nChildren; ppChild != ppEnd; ++ppChild)
            {
                if ((*ppChild)->bVisible)
                    (*ppChild)->Update();
            }
        }
    }
};
struct TextWidget_1404EC8F0 : Widget
{
    char unk0x68[0x20];
    String_140035890 tText;                 // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
    __forceinline void SetText(const FixedString<512>& tNewText)
    {
        sub_0000000140069E00(&tText, tNewText.pData, tNewText.nSize);
        sub_00000001406770C0();
    }
};
struct CheckBox_1404EC460 : Widget
{
    char unk0x68[0xA20];
    bool bChecked;                          // 0xA88
};
struct TextBox_1404EC460 : Widget
{
    char unk0x68[0x4F0];
    const char* szText;                     // 0x558
    unsigned long long nLength;             // 0x560
};
Widget* sub_00000001404DEA80();   // 0x00000001404DEA80
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80
void sub_0000000140670F90(Widget* pWidget, int nIndex);   // 0x0000000140670F90

struct Panel_1404EC460 : Widget
{
    char unk0x068[0x2A0];
    String_140035890 tCreateText;           // 0x308
    String_140035890 tPasswordText;         // 0x330
    bool bPrivate;                          // 0x358
    char unk0x359[0x2F];
    int nTab;                               // 0x388
    char unk0x38C[0xA4];
    Widget* pNameArea;                      // 0x430
    Widget* pPasswordArea;                  // 0x438
    char unk0x440[0x08];
    TextBox_1404EC460* pName;               // 0x448
    TextBox_1404EC460* pPassword;           // 0x450
    TextWidget_1404EC8F0* pTitle;           // 0x458
    char unk0x460[0x30];
    Widget* pMaxLevel;                      // 0x490
    CheckBox_1404EC460* pLimitLevel;        // 0x498

    GameParams_1404EC460 GetParams() const;   // 0x00000001404EC460

    __forceinline FixedString<61> MakeGameName() const
    {
        const GameParams_1404EC460 tParams = GetParams();
        FixedString<61> tName;
        if (nTab == 0)
            sub_0000000140069E00(&tName, tParams.szName, TextLength(tParams.szName));
        else
            sub_000000014005EE10(reinterpret_cast<String_140035890*>(&tName), "_%di%d", tParams.nQuestLevel, tParams.nMode);
        return tName;
    }
    __forceinline bool CanCreate() const
    {
        return nTab != 0
            || (bPrivate && pName && pNameArea && pNameArea->bVisible && pPasswordArea && !pPasswordArea->bVisible)
            || (!bPrivate && pName && pNameArea && pNameArea->bVisible && pPassword && pPasswordArea && pName->nLength && ((pPasswordArea->bVisible && pPassword->nLength) || !pPasswordArea->bVisible));
    }
    __forceinline bool CanAddPassword() const
    {
        return bPrivate && nTab == 0 && pNameArea && pNameArea->bVisible && pName && pName->nLength && pPasswordArea;
    }

    void sub_00000001404EC8F0();
};

// Shows the name the game would get, and the button prompts for what can be done now.
// 0x00000001404EC8F0
void Panel_1404EC460::sub_00000001404EC8F0()
{
    if (pTitle)
    {
        const FixedString<61> tName = MakeGameName();
        pTitle->SetText(FixedString<512>(tName.pData));
    }
    if (Widget* pPrompts = sub_00000001404DEA80())
    {
        if (CanCreate())
            sub_0000000140670C80(pPrompts, 1, tCreateText);
        else
            sub_0000000140670F90(pPrompts, 1);
        if (CanAddPassword())
            sub_0000000140670C80(pPrompts, 2, tPasswordText);
        else
            sub_0000000140670F90(pPrompts, 2);
    }
    if (pLimitLevel && pMaxLevel)
        pMaxLevel->SetActive(pLimitLevel->bChecked);
    UpdateChildren();
}
