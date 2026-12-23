#include "D2Assert.h"

struct D2SkillHotKeyStrc
{
    short nSkill;                           // 0x00
    unsigned char nHand;                    // 0x02
    unsigned int nItemGUID;                      // 0x04
};

struct D2ClientStrc
{
    char _unk0x00[0x520];
    D2SkillHotKeyStrc HotkeySkills[16];     // 0x520
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xD4];
    int nSwitchRightSkillId;                // 0xD4
    int nSwitchLeftSkillId;                 // 0xD8
    unsigned int nSwitchRightSkillFlags;           // 0xDC
    unsigned int nSwitchLeftSkillFlags;            // 0xE0
    char _unk0xE4[0xF0 - 0xE4];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};

struct D2GameStrc;

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline void CLIENTS_SetSkillHotKey(D2ClientStrc* pClient, int nHotkeyId, short nSkillId, unsigned char nHand, unsigned int nItemGUID)
{
    if (pClient)
    {
        pClient->HotkeySkills[nHotkeyId].nSkill = nSkillId;
        pClient->HotkeySkills[nHotkeyId].nHand = nHand;
        pClient->HotkeySkills[nHotkeyId].nItemGUID = nItemGUID;
    }
}

inline D2PlayerDataStrc* UNITS_GetPlayerDataOrNull(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
    {
        return pUnit->pPlayerData;
    }

    return nullptr;
}

inline void UNITS_SetSwitchLeftSkill(D2UnitStrc* pUnit, int nSkillId, unsigned int nFlags)
{
    const int nUnitType = pUnit ? pUnit->dwUnitType : 6;
    if (nUnitType == 0)
    {
        D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
        D2_ASSERT(pPlayerData);
        pPlayerData->nSwitchLeftSkillId = nSkillId;
        pPlayerData->nSwitchLeftSkillFlags = nFlags;
    }
}

inline void UNITS_SetSwitchRightSkill(D2UnitStrc* pUnit, int nSkillId, unsigned int nFlags)
{
    const int nUnitType = pUnit ? pUnit->dwUnitType : 6;
    if (nUnitType == 0)
    {
        D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
        D2_ASSERT(pPlayerData);
        pPlayerData->nSwitchRightSkillId = nSkillId;
        pPlayerData->nSwitchRightSkillFlags = nFlags;
    }
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
    {
        return nullptr;
    }

    return pPlayer->pPlayerData->pClient;
}

// Reads the second eight skill hot keys and the skills of the second weapon set from an old save.
// After Iblis-Codex's PLRSAVE_ReadHotkeySection.
// 0x0000000140315F80
int PLRSAVE_ReadHotkeySection(D2GameStrc* pGame, D2UnitStrc* pPlayer, const unsigned char* pSection, unsigned int nSize, int nUnused, int* pSize)
{
    *pSize = 0;

    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
    if (!pClient)
    {
        return 0;
    }

    *pSize = 0x30;
    if (nSize <= 0x48)
    {
        return 0;
    }

    const unsigned char* pKey = pSection;
    for (int i = 8; i < 16; ++i)
    {
        int nSkillId = pKey[0];
        if (nSkillId >= 156 && nSkillId <= 216)
        {
            nSkillId += 65;
        }
        else if (nSkillId == 255)
        {
            nSkillId = -1;
        }

        CLIENTS_SetSkillHotKey(pClient, i, nSkillId, pKey[1], 0xFFFFFFFF);
        pKey += 6;
    }

    if (nSize > 0x51)
    {
        const int* pSwitch = reinterpret_cast<const int*>(pSection + 0x30);
        const int nLeftSkillId = pSwitch[0];
        const int nRightSkillId = pSwitch[1];
        UNITS_SetSwitchLeftSkill(pPlayer, nLeftSkillId, 0xFFFFFFFF);
        UNITS_SetSwitchRightSkill(pPlayer, nRightSkillId, 0xFFFFFFFF);
        *pSize = 0x38;
    }

    return 0;
}
