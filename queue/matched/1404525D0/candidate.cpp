struct Game; struct Unit;
struct Game_1404525D0 { char pad[0x170]; int nFrame; };
struct Link_1404525D0 { unsigned char nType; char pad[0x37]; Link_1404525D0* pNext; };
struct Unit_1404525D0 { int dwUnitType; int nClass; int nId; int nMode; char pad[0x148 - 0x10]; Link_1404525D0* pLinks; };
struct D2AiControlStrc { int nParam; char pad[0x40]; int nState; };
struct D2GameStrc; struct D2UnitStrc;
struct ModeChange { int mode; D2UnitStrc* unit; D2UnitStrc* target; int x, y; unsigned char direction, event; unsigned short unk22; int velocity; unsigned char distance, done; unsigned short unk2A; };
struct Game_1402EB5B0; struct Unit_1402EB5B0;
void sub_00000001402EB5B0(Game_1402EB5B0* pGame, Unit_1402EB5B0* pUnit);   // 0x00000001402EB5B0
void EVENT_SetEvent(Game* pGame, Unit* pUnit, int nEvent, unsigned int nFrame, int a, int b, int c);   // 0x00000001402EC310
void sub_000000014038C4A0(D2GameStrc* pGame, ModeChange* pInfo, int n);   // 0x000000014038C4A0
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pInfo);   // 0x000000014038CB80
void sub_00000001403D47E0(Game* pGame, Unit* pUnit, int n);   // 0x00000001403D47E0
void sub_00000001403F5EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nState);   // 0x00000001403F5EB0

// 0x00000001404525D0
void sub_00000001404525D0(Game_1404525D0* pGame, Unit_1404525D0* pUnit, D2AiControlStrc** ppData)
{
    D2AiControlStrc* pData = *ppData;
    if (pUnit && pUnit->nMode == 11)
    {
        pData->nState = 1;
        for (Link_1404525D0* pLink = pUnit->pLinks; pLink; )
        {
            Link_1404525D0* pNext = pLink->pNext;
            if (pLink->nType == 2)
                sub_00000001402EB5B0((Game_1402EB5B0*)pGame, (Unit_1402EB5B0*)pLink);
            pLink = pNext;
        }
        EVENT_SetEvent((Game*)pGame, (Unit*)pUnit, 2, pGame->nFrame + 1, 0, 0, 0);
        return;
    }
    if (pData->nState == 4)
    {
        pData->nState = 1;
        ModeChange tInfo;
        sub_000000014038CB80((D2UnitStrc*)pUnit, 10, &tInfo);
        tInfo.target = 0;
        sub_000000014038C4A0((D2GameStrc*)pGame, &tInfo, 1);
        return;
    }
    sub_00000001403F5EB0((D2GameStrc*)pGame, (D2UnitStrc*)pUnit, pData, pData->nParam);
    sub_00000001403D47E0((Game*)pGame, (Unit*)pUnit, 1);
}
