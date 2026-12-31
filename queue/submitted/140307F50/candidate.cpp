#include "D2Assert.h"
#include <string.h>

struct D2HotkeyStrc
{
    unsigned short nSkill;                  // 0x00
    bool bLeftSkill;                        // 0x02
    unsigned int dwFlags;                   // 0x04
};
struct D2ClientStrc
{
    char unk0x000[0x4F0];
    D2HotkeyStrc HotkeySkills[16];              // 0x4F0
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xC];
    D2PlayerDataStrc* pPlayerData;          // 0x010
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
// What the client sends for a hotkey's skill: the skill in bits 0 to 14 (all set: none), bit 15 for the left button, the hotkey above.
struct PackedSkill
{
    unsigned int dwValue;
};
#pragma pack(push, 1)
struct Command_140307F50
{
    unsigned char nCommand;                 // 0x00
    PackedSkill tPacked;                    // 0x01
    int nItemGUID;                          // 0x05
};
#pragma pack(pop)

inline void Unpack(PackedSkill tPacked, int* pSkill, bool* pLeft)
{
    *pLeft = (tPacked.dwValue & 0xFFFF) > 0x7FFF;
    *pSkill = tPacked.dwValue & 0x7FFF;
}

struct D2DataTablesStrc
{
    char unk0x00[0x11B8];
    int nSkillCount;              // 0x11B8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct D2SkillStrc;
D2SkillStrc* sub_0000000140248AB0(D2UnitStrc* pUnit, int nSkill, int nItemGUID);   // 0x0000000140248AB0
// iblis: differs the same objects under the names this file uses
bool sub_000000014024AAB0(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014024AAB0
// iblis: differs the first argument is the unit, which the definition calls a game
int sub_0000000140367FB0(D2UnitStrc* pUnit, int bLeftSkill, int nSkill);   // 0x0000000140367FB0

inline int GetSkillCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nSkillCount;
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// A player puts a skill on a hotkey: 1 when the slot or the skill is not one the player can use.
// 0x0000000140307F50
int sub_0000000140307F50(D2GameStrc* pGame, D2UnitStrc* pUnit, const void* pData, int nLength)
{
    D2_ASSERT(nLength == sizeof(Command_140307F50));
    Command_140307F50 tCommand;
    memcpy(&tCommand, pData, nLength);
    PackedSkill tPacked = tCommand.tPacked;
    bool bLeftSkill;
    int nSkill;
    Unpack(tPacked, &nSkill, &bLeftSkill);
    const unsigned int nSlot = tPacked.dwValue >> 16;
    if (nSkill == 0x7FFF)
        nSkill = -1;
    else
    {
        if (nSkill >= GetSkillCount(pGame->nItemsTxtVersion))
            return 1;
        if (!sub_000000014024AAB0(pUnit, sub_0000000140248AB0(pUnit, nSkill, tCommand.nItemGUID)))
            return 1;
        if (!sub_0000000140367FB0(pUnit, bLeftSkill, nSkill))
            return 1;
    }
    if (nSlot >= 16)
        return 1;
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
    D2_ASSERT(pClient);
    D2HotkeyStrc* pHotkey = &pClient->HotkeySkills[nSlot];
    pHotkey->nSkill = static_cast<unsigned short>(nSkill);
    pHotkey->bLeftSkill = bLeftSkill;
    pHotkey->dwFlags = tCommand.nItemGUID;
    return 0;
}
