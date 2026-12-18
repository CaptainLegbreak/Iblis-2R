// From Iblis-Codex's OBJECT_AutoOperateQuestObject (1.14d, D2Client). D2R reads the object's mode
// through UNITS_GetUnitMode, gets the local player through two calls, and the path through a getter.
struct D2UnitStrc
{
    unsigned char unk0x00[8];
    int dwUnitId;
};
struct D2DynamicPathStrc;
struct D2BitBufferStrc;

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
D2BitBufferStrc* MONSTER_GetQuestFlags();   // 0x000000014010F180
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void D2Common_10153(D2DynamicPathStrc* pPath);   // 0x0000000140342B40
void UNITMODE_DoUnitAction(int nAction, D2UnitStrc* pUnit, int nType, int nUnitId);   // 0x00000001400FABE0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014009B660
void GFX_RefreshUnitGfx(D2UnitStrc* pUnit, int a2);   // 0x0000000140153110

inline D2UnitStrc* CUNIT_GetPlayerUnit()
{
    return sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId());
}

// 0x00000001401CABA0
char OBJECT_AutoOperateQuestObject(D2UnitStrc* pUnit)
{
    if (!UNITS_GetUnitMode(pUnit))
    {
        D2UnitStrc* pPlayer = CUNIT_GetPlayerUnit();
        if (pPlayer && QUESTRECORD_GetQuestState(MONSTER_GetQuestFlags(), 0x27, 0) && !QUESTRECORD_GetQuestState(MONSTER_GetQuestFlags(), 0x27, 4)
            && DRLG_UnitEdgeDistance(pUnit, CUNIT_GetPlayerUnit()) < 25)
        {
            if (sub_000000014034AE80(pPlayer))
            {
                D2Common_10153(sub_000000014034AE80(pPlayer));
            }

            UNITMODE_DoUnitAction(0x41, pPlayer, 2, pUnit->dwUnitId);
            UNITS_ChangeAnimMode(pUnit, 2);
            GFX_RefreshUnitGfx(pUnit, 0);
        }
    }

    return 1;
}
