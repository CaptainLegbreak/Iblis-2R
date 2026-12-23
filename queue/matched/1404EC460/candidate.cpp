// iblis: std:c++17
#include <cstring>
#include <optional>

struct GameParams_1404EC460
{
    unsigned int nQuestLevel = 0xFFFFFFFF;                   // 0x00
    int nDifficulty = 0;                    // 0x04
    int nMaxLevel = 99;                     // 0x08
    int nMaxPlayers = 8;                    // 0x0C
    int nMode = 0;                          // 0x10
    char szName[61] = {};                   // 0x14
    char szPassword[61] = {};               // 0x51
    bool bTerrorZones = false;              // 0x8E
};
struct Character_140C02A10
{
    char unk0x00[0x122];
    unsigned short nType;                   // 0x122
    unsigned char nLevel;                   // 0x124
};
Character_140C02A10* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs the same object under the type this unit uses
bool sub_0000000140C035C0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140C035C0

struct Entry_1404EC460
{
    int nId;                             // 0x00
    int nLevel;                             // 0x04
    int unk0x08;
};
struct EntryList_1404EC460
{
    Entry_1404EC460* pEntries;              // 0x00
    unsigned long long nEntries;            // 0x08
    unsigned long long nCapacity;           // 0x10
};
extern char g_0000000141E15C20[];   // 0x0000000141E15C20
// iblis: differs the same object under the type this unit uses
struct Quest_140CB8070
{
    char unk0x00[0x10];
    int nLevel;                             // 0x10
    int nId;                             // 0x14
};
extern const Quest_140CB8070 g_0000000141621E30[0x29];   // 0x0000000141621E30

struct CheckBox_1404EC460
{
    char unk0x000[0xA88];
    bool bChecked;                          // 0xA88
};
struct SpinBox_1404EC460
{
    char unk0x0000[0x12E4];
    std::optional<int> tValue;              // 0x12E4
};
struct TextBox_1404EC460
{
    char unk0x000[0x558];
    const char* szText;                     // 0x558
};
struct Panel_1404EC460
{
    char unk0x000[0x2D0];
    std::optional<unsigned int> tSelected;  // 0x2D0
    char unk0x2D8[0xB0];
    int nTab;                               // 0x388
    int nDifficulty;                        // 0x38C
    char unk0x390[0x98];
    CheckBox_1404EC460* pTerrorZones;       // 0x428
    char unk0x430[0x18];
    TextBox_1404EC460* pName;               // 0x448
    TextBox_1404EC460* pPassword;           // 0x450
    char unk0x458[0x30];
    SpinBox_1404EC460* pMaxPlayers;         // 0x488
    SpinBox_1404EC460* pMaxLevel;           // 0x490
    CheckBox_1404EC460* pLimitLevel;        // 0x498
    int nMode;                              // 0x4A0

    GameParams_1404EC460 GetParams() const;
};

inline const Quest_140CB8070* QUESTS_GetRecord(int nId)
{
    if (nId < 0x29 && g_0000000141621E30[nId].nId == nId)
        return &g_0000000141621E30[nId];
    return nullptr;
}

template <unsigned long long N>
inline void CopyText(char (&szTo)[N], const char* szFrom)
{
    const unsigned long long nText = strlen(szFrom);
    const unsigned long long nLength = nText < N - 1 ? nText : N - 1;
    memcpy(szTo, szFrom, nLength);
    szTo[nLength] = 0;
}

// The settings of the game the panel would create.
// 0x00000001404EC460
GameParams_1404EC460 Panel_1404EC460::GetParams() const
{
    GameParams_1404EC460 tParams;
    unsigned int nQuestLevel = 0xFFFFFFFF;
    if (tSelected)
    {
        const Entry_1404EC460 tEntry = ((EntryList_1404EC460*)g_0000000141E15C20)[nTab].pEntries[*tSelected];
        if (tEntry.nLevel != 50)
            nQuestLevel = tEntry.nLevel;
        else if (tEntry.nId != 42)
            nQuestLevel = QUESTS_GetRecord(tEntry.nId)->nLevel;
    }
    tParams.nQuestLevel = nQuestLevel;
    tParams.nDifficulty = nDifficulty;
    tParams.nMaxLevel = 99;
    if (pLimitLevel && pLimitLevel->bChecked && pMaxLevel)
        tParams.nMaxLevel = pMaxLevel->tValue.value_or(99);
    tParams.nMaxPlayers = pMaxPlayers->tValue.value_or(8);
    tParams.nMode = nMode;
    Character_140C02A10* pCharacter = sub_00000001404C9460();
    if (pTerrorZones && pCharacter && sub_0000000140C035C0(pCharacter->nType, nDifficulty, pCharacter->nLevel))
        tParams.bTerrorZones = pTerrorZones->bChecked;
    else
        tParams.bTerrorZones = false;
    if (pName && nTab == 0)
        CopyText(tParams.szName, pName->szText);
    if (pPassword)
        CopyText(tParams.szPassword, pPassword->szText);
    return tParams;
}
