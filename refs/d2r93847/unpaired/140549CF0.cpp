// 0x0000000140549CF0  D2Game\src\Quests\a5q5.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction71_SummitDoor (1.14d 0x0058D6A0). D2R returns 0 for modes above
// 2, keeps the quest's extra data inside the quest data, plays sound 20 and reports success.
struct D2GameStrc;
struct D2UnitStrc;

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
};

struct D2Act5Quest5Strc
{
    unsigned char bAncientsDefeated;                 // +0x00
    char _unk0x01[0x47];
    unsigned char bAncientsActivated;                // +0x48
    char _unk0x49[0x17];
    int nSummitDoorObjectMode;                       // +0x60
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    union
    {
        D2Act5Quest5Strc tQuestDataEx;               // +0x20
    };
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
void sub_00000001405A11A0(D2ObjOperateFnStrc* pOp);   // 0x00000001405A11A0

// 0x0000000140549CF0
int sub_0000000140549CF0(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) > 2)
    {
        return 0;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 35);
    switch (UNITS_GetUnitMode(pOp->hObject))
    {
    case 0:
        if (!pQuestData->tQuestDataEx.bAncientsDefeated)
        {
            UNITS_ChangeAnimMode(pOp->hObject, 1);
            pQuestData->tQuestDataEx.nSummitDoorObjectMode = 2;
            return 1;
        }

        sub_00000001405A11A0(pOp);
        break;

    case 2:
        if (!pQuestData->tQuestDataEx.bAncientsDefeated)
        {
            SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer);
        }
        else if (pQuestData->tQuestDataEx.bAncientsActivated)
        {
            UNITS_ChangeAnimMode(pOp->hObject, 0);
            pQuestData->tQuestDataEx.nSummitDoorObjectMode = 0;
        }
        // fall through

    case 1:
        if (!pQuestData->tQuestDataEx.bAncientsDefeated)
        {
            SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer);
            UNITS_ChangeAnimMode(pOp->hObject, 2);
        }
        else
        {
            pQuestData->tQuestDataEx.nSummitDoorObjectMode = 0;
            UNITS_ChangeAnimMode(pOp->hObject, 0);
        }
        break;
    }

    return 1;
}
