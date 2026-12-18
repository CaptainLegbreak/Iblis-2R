// 0x0000000140484550  Source/D2Game/Game/Clients.cpp
// Adapted from Iblis-Codex ClientAddPlayerToGame (1.14d 0x00539760, Source/D2Game/GAME/Clients.cpp): loads the
// client's player into the game and sends it its state. D2R loads from the room and point only (0x14041AAF0),
// checks the client's game type (+0x6B0) against the game's data set, expands INVMODE_First (body slots 11/12, the
// cursor item) and re-checks each active skill before sending it.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2InventoryStrc;
struct D2SkillStrc;
struct D2SkillListStrc;
struct D2PlayerDataStrc;

struct D2GameStrc
{
    char _unk0x0000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x0107[0x5551];
    unsigned int dwGameType;                         // +0x5658
};

struct D2HotkeySkillStrc
{
    short nSkill;                                    // +0x00
    unsigned char nHand;                             // +0x02
    int nItemGUID;                                   // +0x04
};

struct D2ClientStrc
{
    char _unk0x000[0xC];
    unsigned char bAct;                              // +0x00C
    char _unk0x00D[0x1];
    unsigned short nSaveFlags;                       // +0x00E
    char _unk0x010[0x1C];
    char szName[16];                                 // +0x02C
    char _unk0x03C[0x23C];
    D2UnitStrc* pPlayer;                             // +0x278
    char _unk0x280[0x260];
    unsigned int dwFlags;                            // +0x4E0
    char _unk0x4E4[0xC];
    D2HotkeySkillStrc HotkeySkills[16];              // +0x4F0
    char _unk0x570[0x140];
    unsigned char nGameType;                         // +0x6B0
};

struct D2DataTables
{
    char _unk0x0000[0x11B8];
    unsigned long long nSkillsTxtRecordCount;                // +0x11B8
};

typedef void(*StatListModifiedCallback)(D2UnitStrc*, int, int, D2UnitStrc*);

void LOGMANAGER_LogWritePrefixedLine(const char* szPrefix, const char* szFormat, ...);   // 0x0000000140A21BE0
int sub_000000014041AAF0(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc** ppPlayer, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014041AAF0
void sub_0000000140487470(D2ClientStrc* pClient, D2UnitStrc* pPlayer);   // 0x0000000140487470
int sub_000000014034B370(D2UnitStrc* pPlayer);   // 0x000000014034B370
void sub_0000000140478810(D2ClientStrc* pClient, unsigned char nHeader, int nValue);   // 0x0000000140478810
void sub_00000001404F3AD0(D2UnitStrc* pUnit, int nStatId, int nValue, D2UnitStrc* pOwner);   // 0x00000001404F3AD0
void sub_00000001402F4A40(D2UnitStrc* pUnit, D2UnitStrc* pOwner, StatListModifiedCallback pfCallback);   // 0x00000001402F4A40
int sub_000000014034F760(D2UnitStrc* pUnit);   // 0x000000014034F760
void sub_0000000140425740(D2UnitStrc* pPlayer, D2ClientStrc* pClient);   // 0x0000000140425740
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetItemFromBodyLoc(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x00000001403886D0
void sub_00000001404797A0(D2ClientStrc* pClient, D2UnitStrc* pPlayer, D2UnitStrc* pItem, int nArg);   // 0x00000001404797A0
D2UnitStrc* INVENTORY_GetCursorItem(const D2InventoryStrc* pInventory);   // 0x0000000140388A70
void sub_000000014047EEE0(void* pClient, void* pUnused, void* pArg);   // 0x000000014047EEE0
void UNITS_SetFlag(D2UnitStrc* pItem, int nFlag, int bSet);   // 0x000000014034E140
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
void sub_0000000140477160(unsigned char nDataSet, D2ClientStrc* pClient, unsigned char nIndex, int nSkill, int nHand, int nItemGUID);   // 0x0000000140477160
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2SkillListStrc* UNITS_GetSkillList(D2UnitStrc* pUnit);   // 0x000000014034B6E0
D2SkillStrc* SKILLS_GetLeftSkillFromSkillList(D2SkillListStrc* pSkillList);   // 0x000000014033D1A0
D2SkillStrc* SKILLS_GetRightSkillFromSkillList(D2SkillListStrc* pSkillList);   // 0x000000014033DB60
bool sub_000000014033A660(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014033A660
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs D2R's skill id getter takes the caller's file and line (lea rdx, file; mov r8d, line), as its other callers declare it
int sub_0000000140438F90(D2UnitStrc* pUnit, int bLeft, int nSkillId);   // 0x0000000140438F90
int SKILLS_GetOwnerGUID(const D2SkillStrc* pSkill);   // 0x000000014033CC10
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_000000014047F080(D2ClientStrc* pClient, unsigned char nUnitType, int nUnitGUID, int bLeftSkill, unsigned short nSkillId, int nOwnerGUID);   // 0x000000014047F080
struct D2UnitGUIDStrc
{
    int nValue;
};

void D2GAME_AssignSkill(D2UnitStrc* pUnit, int bLeft, int nSkillId, D2UnitGUIDStrc tOwnerGUID);   // 0x0000000140438A70
// iblis: differs the owner GUID is passed as a 4-byte value object here (mov r9d, -1 kept apart from the other constants)
void sub_00000001404F31A0(D2UnitStrc* pUnit, D2UnitStrc* pOwner, int bForce);   // 0x00000001404F31A0
void sub_0000000140535F20(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140535F20
void sub_00000001405472A0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001405472A0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x0000000140484550
int ClientAddPlayerToGame(D2ClientStrc* ptClient, D2GameStrc* ptGame, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2UnitStrc* pPlayer = nullptr;
#line 747 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(ptGame);
#line 750 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(ptClient);
    ptClient->dwFlags |= 1;
    if (ptGame->nDataSet == 1 && ptClient->bAct >= 5)
    {
        LOGMANAGER_LogWritePrefixedLine("", "[PLAYER CREATE]  ClientAddPlayerToGame()  Error Creating:%s  Error:%d=%s", ptClient->szName, 0x18, "nError");
        ptClient->pPlayer = nullptr;
        return 0x18;
    }

    const int nError = sub_000000014041AAF0(ptGame, ptClient, &pPlayer, pRoom, nX, nY);
    if (nError)
    {
        LOGMANAGER_LogWritePrefixedLine("", "[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:%d=%s", ptClient->szName, nError, "nError");
        ptClient->pPlayer = nullptr;
        return nError;
    }

    switch (ptClient->nGameType)
    {
    case 1:
        if (ptGame->nDataSet != 1)
        {
            ptClient->pPlayer = nullptr;
            return 0x21;
        }
        break;

    case 2:
        if (ptGame->nDataSet != 2)
        {
            ptClient->pPlayer = nullptr;
            return 0x18;
        }
        break;

    case 3:
        if (ptGame->nDataSet != 3)
        {
            ptClient->pPlayer = nullptr;
            return 0x20;
        }
        break;

    default:
        ptClient->pPlayer = nullptr;
        return 0x22;
    }

    if (ptClient->nSaveFlags & 4)
    {
        if (ptClient->nSaveFlags & 8)
        {
            ptClient->pPlayer = nullptr;
            return 0x15;
        }

        if (!(ptGame->dwGameType & 0x800))
        {
            ptClient->pPlayer = nullptr;
            return 0x14;
        }
    }
    else if (ptGame->dwGameType & 0x800)
    {
        ptClient->pPlayer = nullptr;
        return 0x13;
    }

    sub_0000000140487470(ptClient, pPlayer);
    sub_0000000140478810(ptClient, 0x5F, sub_000000014034B370(pPlayer));
    sub_00000001402F4A40(pPlayer, pPlayer, sub_00000001404F3AD0);
    if (sub_000000014034F760(pPlayer))
    {
        sub_0000000140425740(pPlayer, ptClient);
#line 841 "D2Game\\src\\Game\\Clients.cpp"
        D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(UNITS_GetInventory(pPlayer, __FILE__, __LINE__), 11);
        if (pItem)
        {
            sub_00000001404797A0(ptClient, pPlayer, pItem, 0);
        }

#line 843 "D2Game\\src\\Game\\Clients.cpp"
        pItem = INVENTORY_GetItemFromBodyLoc(UNITS_GetInventory(pPlayer, __FILE__, __LINE__), 12);
        if (pItem)
        {
            sub_00000001404797A0(ptClient, pPlayer, pItem, 0);
        }

#line 845 "D2Game\\src\\Game\\Clients.cpp"
        pItem = INVENTORY_GetCursorItem(UNITS_GetInventory(pPlayer, __FILE__, __LINE__));
        if (pItem)
        {
            sub_000000014047EEE0(ptClient, pPlayer, pItem);
        }

        UNITS_SetFlag(pPlayer, 0x200000, 1);
    }

    for (int i = 0; i < 16; ++i)
    {
        if (ptClient->HotkeySkills[i].nSkill >= 0 && ptClient->HotkeySkills[i].nSkill < NarrowCast<int>(DATATBLS_GetDataTables(ptGame->nDataSet)->nSkillsTxtRecordCount))
        {
            sub_0000000140477160(ptGame->nDataSet, ptClient, i, ptClient->HotkeySkills[i].nSkill, ptClient->HotkeySkills[i].nHand, ptClient->HotkeySkills[i].nItemGUID);
        }
    }

    if (UNITS_GetPlayerData(pPlayer))
    {
        D2SkillStrc* pLeftSkill = SKILLS_GetLeftSkillFromSkillList(UNITS_GetSkillList(pPlayer));
#line 864 "D2Game\\src\\Game\\Clients.cpp"
        if (sub_000000014033A660(pPlayer, pLeftSkill) && sub_0000000140438F90(pPlayer, 1, sub_000000014033E080(pLeftSkill, __FILE__, __LINE__)))
        {
            const int nOwnerGUID = SKILLS_GetOwnerGUID(pLeftSkill);
#line 867 "D2Game\\src\\Game\\Clients.cpp"
            const int nSkillId = sub_000000014033E080(pLeftSkill, __FILE__, __LINE__);
#line 867 "D2Game\\src\\Game\\Clients.cpp"
            const int nUnitGUID = UNITS_GetUnitId(pPlayer, __FILE__, __LINE__);
            const int nUnitType = UNITS_GetUnitType(pPlayer);
            sub_000000014047F080(ptClient, nUnitType, nUnitGUID, 1, nSkillId, nOwnerGUID);
        }
        else
        {
            D2GAME_AssignSkill(pPlayer, 1, 0, D2UnitGUIDStrc{ -1 });
        }

        D2SkillStrc* pRightSkill = SKILLS_GetRightSkillFromSkillList(UNITS_GetSkillList(pPlayer));
#line 870 "D2Game\\src\\Game\\Clients.cpp"
        if (sub_000000014033A660(pPlayer, pRightSkill) && sub_0000000140438F90(pPlayer, 0, sub_000000014033E080(pRightSkill, __FILE__, __LINE__)))
        {
            const int nOwnerGUID = SKILLS_GetOwnerGUID(pRightSkill);
#line 873 "D2Game\\src\\Game\\Clients.cpp"
            const int nSkillId = sub_000000014033E080(pRightSkill, __FILE__, __LINE__);
#line 873 "D2Game\\src\\Game\\Clients.cpp"
            const int nUnitGUID = UNITS_GetUnitId(pPlayer, __FILE__, __LINE__);
            const int nUnitType = UNITS_GetUnitType(pPlayer);
            sub_000000014047F080(ptClient, nUnitType, nUnitGUID, 0, nSkillId, nOwnerGUID);
        }
        else
        {
            D2GAME_AssignSkill(pPlayer, 0, 0, D2UnitGUIDStrc{ -1 });
        }
    }

    sub_00000001402F4A40(pPlayer, pPlayer, sub_00000001404F3AD0);
    sub_00000001404F31A0(pPlayer, pPlayer, 1);
    sub_0000000140535F20(ptGame, pPlayer);
    if (ptGame->nDataSet != 1)
    {
        sub_00000001405472A0(ptGame, pPlayer);
    }

    return 0;
}
