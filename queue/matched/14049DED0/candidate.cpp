struct Game; struct Unit;
struct Game_14049DED0 { char pad[0x170]; int nFrame; };
struct Link_14049DED0 { unsigned char nType; char pad[0x37]; Link_14049DED0* pNext; };
struct Unit_14049DED0 { int dwUnitType; int nClass; int nId; int nMode; char pad[0x148 - 0x10]; Link_14049DED0* pLinks; };
struct D2AiControlStrc { int nParam; char pad[0x40]; int nState; };
struct D2GameStrc; struct D2UnitStrc;
struct ModeChange { int mode; D2UnitStrc* unit; D2UnitStrc* target; int x, y; unsigned char direction, event; unsigned short unk22; int velocity; unsigned char distance, done; unsigned short unk2A; };
struct Game_140335020; struct Unit_140335020;
void sub_0000000140335020(Game_140335020* pGame, Unit_140335020* pUnit);   // 0x0000000140335020
void EVENT_SetEvent(Game* pGame, Unit* pUnit, int nEvent, unsigned int nFrame, int a, int b, int c);   // 0x0000000140336780
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pInfo, int n);   // 0x00000001403E4A40
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pInfo);   // 0x00000001403E5120
void sub_000000014042C5B0(Game* pGame, Unit* pUnit, int n);   // 0x000000014042C5B0
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nState);   // 0x0000000140441530

// 0x000000014049DED0
void sub_000000014049DED0(Game_14049DED0* pGame, Unit_14049DED0* pUnit, D2AiControlStrc** ppData)
{
    D2AiControlStrc* pData = *ppData;
    if (pUnit && pUnit->nMode == 11)
    {
        pData->nState = 1;
        for (Link_14049DED0* pLink = pUnit->pLinks; pLink; )
        {
            Link_14049DED0* pNext = pLink->pNext;
            if (pLink->nType == 2)
                sub_0000000140335020((Game_140335020*)pGame, (Unit_140335020*)pLink);
            pLink = pNext;
        }
        EVENT_SetEvent((Game*)pGame, (Unit*)pUnit, 2, pGame->nFrame + 1, 0, 0, 0);
        return;
    }
    if (pData->nState == 4)
    {
        pData->nState = 1;
        ModeChange tInfo;
        sub_00000001403E5120((D2UnitStrc*)pUnit, 10, &tInfo);
        tInfo.target = 0;
        sub_00000001403E4A40((D2GameStrc*)pGame, &tInfo, 1);
        return;
    }
    sub_0000000140441530((D2GameStrc*)pGame, (D2UnitStrc*)pUnit, pData, pData->nParam);
    sub_000000014042C5B0((Game*)pGame, (Unit*)pUnit, 1);
}
