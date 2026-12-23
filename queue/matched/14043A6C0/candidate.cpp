// argument 6 of DropItem (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                             // 0x00
    int dwClassId;                              // 0x04
    int dwUnitId;                               // 0x08
    unsigned int mode;                          // 0x0C
    char unk0x10[0x108];
    unsigned int dwDropItemCode;                // 0x118
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                      // 0x00
    unsigned int nHighSeed;                     // 0x04
};

struct D2QuestDataStrc
{
    int id;                                     // 0x00
    char unk0x04[0x28];
    int nToDrop;                                // 0x2C
    int nEyes;                                  // 0x30
    int nBrains;                                // 0x34
    int nHearts;                                // 0x38
    char unk0x3C[8];
    unsigned char bEye;                         // 0x44
    unsigned char bBrain;                       // 0x45
    unsigned char bHeart;                       // 0x46
    char unk0x47[0x2C9];
    D2QuestDataStrc* next;                      // 0x310
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;                // 0x00
    char unk0x08[0x1C];
    D2SeedStrc pSeed;                           // 0x24
};

struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;             // 0x21D8
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                          // 0x00
    D2UnitStrc* hObject;                        // 0x08
    D2UnitStrc* hPlayer;                        // 0x10
};

struct Context;
struct Context3EB720;
struct Game;
struct Unit;

int sub_000000014036BA20(Context* pOp);   // 0x000000014036BA20
void sub_00000001403EEA60(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, int nQuality);   // 0x00000001403EEA60
D2UnitStrc* DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pDrop, int nPrefix, int bInitSeed);   // 0x000000014032CE10
// iblis: differs it returns the item, which the callers test; the third argument is a quality (2 or 7), not a unit
void Drop(Context3EB720* pOp, int nObjects);   // 0x00000001403EECE0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, int (*pfCallback)(D2GameStrc*, D2UnitStrc*, void*));   // 0x0000000140378CE0
int sub_000000014043A180(Game* pGame, Unit* pPlayer);   // 0x000000014043A180

inline unsigned int GetAnimMode(D2UnitStrc* pUnit) { return pUnit ? pUnit->mode : 0; }

inline void SetDropCode(D2UnitStrc* pUnit, unsigned int dwCode)
{
    D2_ASSERT(pUnit);
    pUnit->dwDropItemCode = dwCode;
}

inline D2QuestDataStrc* GetQuest(D2GameStrc* pGame, int nQuest)
{
    if (pGame->pQuestControl)
    {
        for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == nQuest)
                return pQuest;
        }
    }
    return nullptr;
}

inline D2SeedStrc* GetGlobalSeed(D2GameStrc* pGame)
{
    if (pGame->pQuestControl)
        return &pGame->pQuestControl->pSeed;

    D2_ASSERT(pGame->pQuestControl);
    return nullptr;
}

inline unsigned long long RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return lSeed;
}

inline unsigned int RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
            return (unsigned int)RollRandomNumber(pSeed) % nMax;
        return (unsigned int)RollRandomNumber(pSeed) & (nMax - 1);
    }
    return 0;
}

inline int RollRange(D2SeedStrc* pSeed, int nMin, int nMax) { return RollLimitedRandomNumber(pSeed, nMax - nMin) + nMin; }

// The chest with Khalim's Brain: gold, one quest item for each player who needs it, then its other drops.
// 0x000000014043A6C0
int OBJECTS_OperateFunction59_KhalimChest(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (GetAnimMode(pOp->hObject))
        return 0;

    D2_ASSERT(sub_000000014036BA20(reinterpret_cast<Context*>(pOp)));

    int nGold = RollRange(GetGlobalSeed(pOp->pGame), 5, 10);
    for (int i = 0; i < nGold; ++i)
        sub_00000001403EEA60(pOp->pGame, pOp->hObject, 0x20646C67, 2);

    SetDropCode(pOp->hObject, 0x20726271);

    D2QuestDataStrc* pQuest = GetQuest(pOp->pGame, 16);
    pQuest->nToDrop = 0;
    SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->hPlayer, reinterpret_cast<int (*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_000000014043A180));

    for (int i = 0; i < pQuest->nToDrop; ++i)
    {
        int nItemLevel;
        if (DropItem(pOp->pGame, pOp->hObject, 2, &nItemLevel, nullptr, 0, 1))
        {
            ++pQuest->nBrains;
            pQuest->bBrain = 1;
        }
    }

    Drop(reinterpret_cast<Context3EB720*>(pOp), 4);
    D2_ASSERT(GetAnimMode(pOp->hObject));
    return 1;
}
