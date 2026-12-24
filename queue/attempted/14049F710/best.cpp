// iblis: std:c++17
#include <cstring>
#include <optional>

struct GameParams_14049F710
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
struct Character_140B87E20
{
    char unk0x00[0x122];
    unsigned short nType;                   // 0x122
    unsigned char nLevel;                   // 0x124
};
Character_140B87E20* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs the same object under the type this unit uses
bool sub_0000000140B889E0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140B889E0

struct Entry_14049F710
{
    int nId;                             // 0x00
    int nLevel;                             // 0x04
    int unk0x08;
};
struct EntryList_14049F710
{
    Entry_14049F710* pEntries;              // 0x00
    unsigned long long nEntries;            // 0x08
    unsigned long long nCapacity;           // 0x10
};
extern EntryList_14049F710 g_0000000141D269A0[9];   // 0x0000000141D269A0
struct Quest_140C3CE90
{
    char unk0x00[0x10];
    int nLevel;                             // 0x10
    int nId;                             // 0x14
};
extern const Quest_140C3CE90 g_000000014156BFC0[0x29];   // 0x000000014156BFC0

struct CheckBox_14049F710
{
    char unk0x000[0xA88];
    bool bChecked;                          // 0xA88
};
struct SpinBox_14049F710
{
    char unk0x0000[0x12E4];
    std::optional<int> tValue;              // 0x12E4
};
struct TextBox_14049F710
{
    char unk0x000[0x558];
    const char* szText;                     // 0x558
};
struct Panel_14049F710
{
    char unk0x000[0x2D0];
    std::optional<unsigned int> tSelected;  // 0x2D0
    char unk0x2D8[0xB0];
    int nTab;                               // 0x388
    int nDifficulty;                        // 0x38C
    char unk0x390[0x98];
    CheckBox_14049F710* pTerrorZones;       // 0x428
    char unk0x430[0x18];
    TextBox_14049F710* pName;               // 0x448
    TextBox_14049F710* pPassword;           // 0x450
    char unk0x458[0x30];
    SpinBox_14049F710* pMaxPlayers;         // 0x488
    SpinBox_14049F710* pMaxLevel;           // 0x490
    CheckBox_14049F710* pLimitLevel;        // 0x498
    int nMode;                              // 0x4A0

    GameParams_14049F710 GetParams() const;
};

inline const Quest_140C3CE90* QUESTS_GetRecord(int nId)
{
    if (nId < 0x29 && g_000000014156BFC0[nId].nId == nId)
        return &g_000000014156BFC0[nId];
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
// 0x000000014049F710
GameParams_14049F710 Panel_14049F710::GetParams() const
{
    GameParams_14049F710 tParams;
    unsigned int nQuestLevel = 0xFFFFFFFF;
    if (tSelected)
    {
        const Entry_14049F710 tEntry = g_0000000141D269A0[nTab].pEntries[*tSelected];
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
    Character_140B87E20* pCharacter = sub_000000014047D030();
    if (pTerrorZones && pCharacter && sub_0000000140B889E0(pCharacter->nType, nDifficulty, pCharacter->nLevel))
        tParams.bTerrorZones = pTerrorZones->bChecked;
    else
        tParams.bTerrorZones = false;
    if (pName && nTab == 0)
        CopyText(tParams.szName, pName->szText);
    if (pPassword)
        CopyText(tParams.szPassword, pPassword->szText);
    return tParams;
}
