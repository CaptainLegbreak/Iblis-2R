// iblis: std:c++17
// 0x00000001404B6160  Source/D2Game/Player/PlrMsg.cpp
// Adapted from Iblis-Codex D2GAME_PACKETCALLBACK_Rcv0x41_Resurrect (1.14d 0x0054C0E0, Source/D2Game/PLAYER/PlrMsg.cpp):
// a dead player asks to be resurrected in town. D2R asserts the packet size and the softcore flag instead of
// refusing, and reports a resurrect request from a living player, or in a hardcore game, to the game's
// suspicious-activity service (pGame +0x1AAA0, vtable +0x50, keyed by a GUID string) and logs it ("MSGC").
#include "D2Assert.h"

typedef unsigned long long Size;

extern "C" void* memcpy(void* pDest, const void* pSrc, Size nSize);
#pragma intrinsic(memcpy)

struct D2UnitStrc;
struct D2SkillStrc;
struct D2ActiveRoomStrc;

struct DamageAllocator;

struct DamageAllocator
{
    virtual void V00();
    virtual void* Alloc(Size nSize, Size nAlign);   // +0x08
    virtual void V10();
    virtual void V18();
    virtual void Free(void* pBlock);                // +0x20
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct BlzString;
void sub_0000000140076210_Reserve(BlzString* pString, Size nCapacity);   // 0x0000000140076210
// iblis: differs the same blz::string reserve; the tree names the 256-byte-buffer string LootFilterString, this one has a 16-byte buffer

struct BlzString
{
    char* szData;                                    // +0x00
    Size nLength;                                    // +0x08
    Size nCapacity;                                  // +0x10
    char aBuffer[0x10];                              // +0x18

    template <Size N>
    BlzString(const char (&szString)[N])
    {
        const Size n = N - 1;
        szData = aBuffer;
        nLength = 0;
        nCapacity = 0x800000000000000F;
        szData[0] = '\0';
        sub_0000000140076210_Reserve(this, n);
        memcpy(szData, szString, n);
        szData[n] = '\0';
        nLength = n;
    }

    ~BlzString()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pBlock = szData;
            FOG_GetAllocator()->Free(pBlock);
        }
    }
};

struct D2SuspiciousActivityService;

struct D2SuspiciousActivityService
{
    virtual void V00();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void V40();
    virtual void V48();
    virtual bool Report(const BlzString& tKey);   // +0x50
};

template <typename T>
struct BlzUniquePtr
{
    T* pObject;

    T* operator->() const
    {
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
        D2_ASSERT(pObject != nullptr);
        return pObject;
    }
};

struct D2GameStrc
{
    char _unk0x00000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x00107[0x5551];
    unsigned int dwGameType;                         // +0x5658
    char _unk0x0565C[0x153EC];
    char tUnk1AA48[0x58];                            // +0x1AA48
    BlzUniquePtr<D2SuspiciousActivityService> pSuspiciousActivity;   // +0x1AAA0
};

struct D2ClientStrc
{
    char _unk0x00[0x7C];
    unsigned int nAccountCreated;                    // +0x7C
    unsigned char nAddress[4];                       // +0x80
    int n84;                                         // +0x84
};

void LOGMANAGER_LogWritePrefixedLine(const char* szPrefix, const char* szFormat, ...);   // 0x0000000140A21BE0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
const char* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
// iblis: differs the player data begins with the character name, which this caller passes to the log as is
enum D2ClientSaveFlags : unsigned short
{
};

int CLIENTS_CheckFlag(D2ClientStrc* pClient, D2ClientSaveFlags eFlag);   // 0x0000000140486900
// iblis: differs the flag is a 16-bit enum here (mov ebx, 4 before the client lookup, movzx edx, bx at the call)
void D2GAME_RefreshPassiveSkills(D2UnitStrc* pUnit);   // 0x00000001404388B0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
int sub_00000001402F4E20(D2UnitStrc* pUnit);   // 0x00000001402F4E20
int STATLIST_GetMaxStaminaFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4F20
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
void sub_00000001404F3AD0(D2UnitStrc* pUnit, int nStatId, int nValue, D2UnitStrc* pOwner, unsigned short nLayer);   // 0x00000001404F3AD0
// iblis: differs D2R passes a fifth argument, a 16-bit 0 on the stack ([rsp+0x20])
void sub_00000001405472A0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001405472A0
void sub_0000000140598E90(D2UnitStrc* pPlayer);   // 0x0000000140598E90
void sub_0000000140598F70(D2UnitStrc* pPlayer, void* pArg);   // 0x0000000140598F70
void sub_00000001405989C0(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pPlayer);   // 0x00000001405989C0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
unsigned char sub_0000000143E2B5C8_Unknown(unsigned char nDataSet, int nLevelId);
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int DUNGEON_GetTownLevelIdFromActNo(unsigned char nDataSet, unsigned char nAct);   // 0x00000001402EF990
void sub_0000000140488180(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nDestinationLevelId, int nTileCalc);   // 0x0000000140488180
void sub_000000014042D2C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nMode, int nArg5, int nArg6, int nArg7, int nArg8);   // 0x000000014042D2C0
D2SkillStrc* UNITS_GetLeftSkill(D2UnitStrc* hUnit);   // 0x000000014034A540
D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* hUnit);   // 0x000000014034B400
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs D2R's skill id getter takes the caller's file and line (lea rdx, file; mov r8d, line), as its other callers declare it
int SKILLS_GetOwnerGUID(const D2SkillStrc* pSkill);   // 0x000000014033CC10
void D2GAME_AssignSkill(D2UnitStrc* pUnit, int bLeft, int nSkillId, int nOwnerGUID);   // 0x0000000140438A70

// 0x00000001404B6160
int D2GAME_PACKETCALLBACK_Rcv0x41_Resurrect(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pPacket, int nSize)
{
#line 6714 "D2Game\\src\\Player\\PlrMsg.cpp"
    D2_ASSERT(nSize == 1);
    if (UNITS_GetUnitMode(pUnit) != 17)
    {
        if (pGame->pSuspiciousActivity->Report(BlzString("A23ED6E7-7126-4F00-8881-41D404B5975F")))
        {
#line 6717 "D2Game\\src\\Player\\PlrMsg.cpp"
            LOGMANAGER_LogWritePrefixedLine("MSGC", "\tA23ED6E7-7126-4F00-8881-41D404B5975F\tAccountCreated: %u\tCharacter: %s\tAddress: %u.%u.%u.%u\tPlayer is not dead. player: %u.", SUNIT_GetClientFromPlayer(pUnit)->nAccountCreated, UNITS_GetPlayerData(pUnit), SUNIT_GetClientFromPlayer(pUnit)->nAddress[0], SUNIT_GetClientFromPlayer(pUnit)->nAddress[1], SUNIT_GetClientFromPlayer(pUnit)->nAddress[2], SUNIT_GetClientFromPlayer(pUnit)->nAddress[3], UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
        }

        return 1;
    }

    if (pGame->dwGameType & 0x800)
    {
        if (pGame->pSuspiciousActivity->Report(BlzString("1659DB4E-3E6F-4CF6-A760-371C932ACE47")))
        {
#line 6720 "D2Game\\src\\Player\\PlrMsg.cpp"
            LOGMANAGER_LogWritePrefixedLine("MSGC", "\t1659DB4E-3E6F-4CF6-A760-371C932ACE47\tAccountCreated: %u\tCharacter: %s\tAddress: %u.%u.%u.%u\tThe game is a hardcore game. player: %u.", SUNIT_GetClientFromPlayer(pUnit)->nAccountCreated, UNITS_GetPlayerData(pUnit), SUNIT_GetClientFromPlayer(pUnit)->nAddress[0], SUNIT_GetClientFromPlayer(pUnit)->nAddress[1], SUNIT_GetClientFromPlayer(pUnit)->nAddress[2], SUNIT_GetClientFromPlayer(pUnit)->nAddress[3], UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
        }

        return 1;
    }

#line 6722 "D2Game\\src\\Player\\PlrMsg.cpp"
#line 6722 "D2Game\\src\\Player\\PlrMsg.cpp"
    D2_ASSERT(!CLIENTS_CheckFlag(SUNIT_GetClientFromPlayer(pUnit), static_cast<D2ClientSaveFlags>(4)));
    D2GAME_RefreshPassiveSkills(pUnit);
    const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
    const int nMaxMana = sub_00000001402F4E20(pUnit);
    const int nMaxStamina = STATLIST_GetMaxStaminaFromUnit(pUnit);
    STATLIST_SetUnitStat(pUnit, 6, nMaxLife, 0);
    STATLIST_SetUnitStat(pUnit, 8, nMaxMana, 0);
    STATLIST_SetUnitStat(pUnit, 10, nMaxStamina, 0);
    sub_00000001404F3AD0(pUnit, 6, nMaxLife, pUnit, 0);
    sub_00000001404F3AD0(pUnit, 8, nMaxMana, pUnit, 0);
    sub_00000001404F3AD0(pUnit, 10, nMaxStamina, pUnit, 0);
    sub_00000001405472A0(pGame, pUnit);
    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
    if (pClient && pClient->n84 != 0)
    {
        sub_0000000140598E90(pUnit);
    }

    sub_0000000140598F70(pUnit, pGame->tUnk1AA48);
    sub_00000001405989C0(pGame, pClient, pUnit);
    sub_000000014034EE20(pUnit, 1);
    STATES_ToggleState(pUnit, 54, 1);
    STATES_ToggleState(pUnit, 54, 0);
    sub_0000000143E2B5C8_Unknown(pGame->nDataSet, 0);
    const unsigned char nSourceAct = sub_0000000143E2B5C8_Unknown(pGame->nDataSet, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit)));
    const int nTownLevelId = DUNGEON_GetTownLevelIdFromActNo(pGame->nDataSet, nSourceAct);
    sub_0000000140488180(pGame, pUnit, nTownLevelId, 0);
    sub_000000014042D2C0(pGame, pUnit, nullptr, 1, 0, 0, 1, 0);
    D2SkillStrc* pLeftSkill = UNITS_GetLeftSkill(pUnit);
    if (pLeftSkill)
    {
        const int nOwnerGUID = SKILLS_GetOwnerGUID(pLeftSkill);
#line 6764 "D2Game\\src\\Player\\PlrMsg.cpp"
        const int nSkillId = sub_000000014033E080(pLeftSkill, __FILE__, __LINE__);
        D2GAME_AssignSkill(pUnit, 1, nSkillId, nOwnerGUID);
    }

    D2SkillStrc* pRightSkill = UNITS_GetRightSkill(pUnit);
    if (pRightSkill)
    {
        const int nOwnerGUID = SKILLS_GetOwnerGUID(pRightSkill);
#line 6766 "D2Game\\src\\Player\\PlrMsg.cpp"
        const int nSkillId = sub_000000014033E080(pRightSkill, __FILE__, __LINE__);
        D2GAME_AssignSkill(pUnit, 0, nSkillId, nOwnerGUID);
    }

    return 0;
}
