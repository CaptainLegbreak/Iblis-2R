// 0x0000000140475840  D2Game\src\Items\ItemMode.cpp
// Converted by tools/codex_convert.py from Iblis-Codex's ITEMMODE_GetBookSkillId (1.14d 0x0055BFF0, Source/D2Game/ITEMS/ItemMode.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

struct D2AnimDataRecordStrc;
struct D2AnimSeqTxt;
struct D2BooksTxt;
struct D2CltUnitEventStrc;
struct D2CombatStrc;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;
struct D2EventTimerStrc;
struct D2GameStrc;
struct D2GfxLightStrc;
struct D2HoverTextStrc;
struct D2InventoryStrc;
struct D2ItemDataStrc;
struct D2MissileDataStrc;
struct D2MonsterDataStrc;
struct D2ObjectDataStrc;
struct D2PacketListStrc;
struct D2PlayerDataStrc;
struct D2QuestChainStrc;
union D2SeedStrc;
struct D2SkillListStrc;
struct D2StatListExStrc;
struct D2StaticPathStrc;
struct D2TimerArgStrc;
struct D2UnitEventStrc;
struct D2UnitGfxDataStrc;
struct D2UnitPacketListStrc;
struct D2UnitStrc;

struct D2BooksTxt
{
    unsigned short wStr;
    unsigned char nSpellIcon;
    unsigned char pad0x03;
    int dwPSpell;
    int dwScrollSkillId;
    int dwBookSkillId;
    unsigned int dwBaseCost;
    int dwCostPerCharge;
    int dwScrollSpellCode;
    int dwBookSpellCode;
};
union D2SeedStrc
{
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
    unsigned __int64 lSeed;
};
struct D2UnitStrc
{
    int dwUnitType;
    int dwClassId;
    unsigned int dwUnitId;
    union
    {
        int dwAnimMode;
        int dwItemMode;
        int dwMissileMode;
    };
    union
    {
        D2PlayerDataStrc* pPlayerData;
        D2ItemDataStrc* pItemData;
        D2MonsterDataStrc* pMonsterData;
        D2ObjectDataStrc* pObjectData;
        D2MissileDataStrc* pMissileData;
    };
    unsigned char nAct;
    unsigned char pad0x19[0x3];
    D2DrlgActStrc* pDrlgAct;
    D2SeedStrc pSeed;
    unsigned int dwInitSeed;
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
    D2AnimSeqTxt* pAnimSeq;
    int dwSeqFrameCount;
    int dwSeqFrame;
    unsigned int dwSeqSpeed;
    int dwSeqMode;
    int nSeqCurrentFramePrecise;
    int dwFrameCountPrecise;
    short wAnimSpeed;
    unsigned char nActionFrame;
    unsigned char pad0x4F;
    D2AnimDataRecordStrc* pAnimData;
    D2UnitGfxDataStrc* pGfxData;
    D2UnitGfxDataStrc* pGfxDataCopy;
    D2StatListExStrc* pStatListEx;
    D2InventoryStrc* pInventory;
    union
    {
        struct // server unit
        {
            int dwInteractGUID;
            int dwInteractType;
            unsigned char nInteract;
            unsigned char pad0x6D;
            unsigned short nUpdateType;
            D2UnitStrc* pUpdateUnit;
            D2QuestChainStrc* pQuestEventList;
            unsigned char bSparkChest;
            D2TimerArgStrc* pTimerArg;
            D2GameStrc* pGame;
            unsigned char unused0x84[0xC];
            D2UnitEventStrc* pSrvUnitEventsList;
        };
        struct // client unit
        {
            D2GfxLightStrc* pLight;
            int dwStartLight;
            int nPaletteIndex;
            unsigned char bUnitSfx;
            int dwSfxMode;
            void* pUnitSfxData;
            unsigned int dwSfxTicks;
            unsigned int dwSfxAsyncTicks;
            unsigned int dwSfxStepTicks;
            int bHasActiveSound;
            unsigned short nLastClickX;
            unsigned short nLastClickY;
            D2CltUnitEventStrc* pCltTimerList;
        };
    };
    int dwOwnerType;
    int dwOwnerGUID;
    int dwKillerType;
    int dwKillerGUID;
    D2HoverTextStrc* pHoverText;
    D2SkillListStrc* pSkills;
    D2CombatStrc* pCombat;
    int dwLastHitClass;
    unsigned char unused0xB4[0x4];
    unsigned int dwDropItemCode;
    unsigned char unused0xBC[0x8];
    unsigned int dwFlags;
    unsigned int dwFlagEx;
    void* pUnused0xCC;
    int dwNodeIndex;
    unsigned int dwTickCount;
    union
    {
        unsigned int dwSrvTickCount;
        D2PacketListStrc* pPacketList;
    };
    D2EventTimerStrc* pTimer;
    D2UnitStrc* pChangeNextUnit;
    D2UnitStrc* pListNext;
    D2UnitStrc* ptRoomNext;
    D2UnitPacketListStrc* pMsgFirst;
    D2UnitPacketListStrc* pMsgLast;
};


unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit);   // 0x000000014034A0E0
int ITEMS_CheckItemTypeId(D2UnitStrc* pItem, int nItemType);   // 0x0000000140373890
D2BooksTxt* DATATBLS_GetBooksTxtRecord(unsigned char nDataFlag, int nIndex);   // 0x0000000140313C50
unsigned short ITEMS_GetSuffixId(D2UnitStrc* pItem, int nSuffixNo);   // 0x000000014036CDE0


// 0x0000000140475840
int ITEMMODE_GetBookSkillId(D2UnitStrc* pItem)
{
#line 502 "D2Game\\src\\Items\\ItemMode.cpp"
    D2_ASSERT(pItem);

    if (ITEMS_CheckItemTypeId(pItem, 0x16) || ITEMS_CheckItemTypeId(pItem, 0x12))
    {
        const unsigned char nDataFlag = UNITS_GetDataSet(pItem);
        D2BooksTxt* pBooksTxtRecord = DATATBLS_GetBooksTxtRecord(nDataFlag, ITEMS_GetSuffixId(pItem, 0));
        if (pBooksTxtRecord)
        {
            if (ITEMS_CheckItemTypeId(pItem, 0x16))
            {
                return pBooksTxtRecord->dwScrollSkillId;
            }

            if (ITEMS_CheckItemTypeId(pItem, 0x12))
            {
                return pBooksTxtRecord->dwBookSkillId;
            }
        }
    }

    return -1;
}
