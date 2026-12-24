#include "D2Assert.h"
struct D2GameStrc;struct D2UnitStrc;struct D2StatListStrc;
struct UnitEvent{unsigned char type;char p01[0x37];UnitEvent*next;};
struct D2StatListStrc{char p00[0x1C];int flags,state;float expiry;};
struct D2UnitStrc{int dwUnitType,dwClassId,id,mode;char p10[0x138];UnitEvent*events;};
struct D2GameStrc{char p00[0x106];unsigned char version;char p107[0x69];int dwGameFrame;};
struct D2ItemsTxt{char p00[0x98];short wState;char p9A[4];short wStat[3];unsigned dwCalc[3],dwLen;};
struct D2ItemStatCostTxt{char p00[0x2E];unsigned short wMaxStat;};
struct Tables{char p00[0x2D0];int stateCount;char p2D4[0xFC4];int statCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
D2ItemStatCostTxt*StatCost(unsigned char,int); // 0x00000001400F94C0
int GetBase(D2StatListStrc*,int,D2ItemStatCostTxt*); // 0x0000000140250EA0
D2StatListStrc*AllocateList(unsigned,int,int,unsigned); // 0x0000000140253420
void D2COMMON_10475_PostStatToStatList(D2UnitStrc*,D2StatListStrc*,int); // 0x0000000140253E30
int SetStat(unsigned char,D2StatListStrc*,int,int,unsigned short); // 0x0000000140254220
void STATLIST_SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x0000000140254410
void AddStat(D2UnitStrc*,int,int); // 0x00000001402544F0
int STATLIST_UnitGetStatValue(D2UnitStrc*,int,unsigned short); // 0x0000000140254590
D2StatListStrc*STATLIST_GetStatListFromUnitAndState(D2UnitStrc*,int); // 0x0000000140254A60
using RemoveCallback=void(*)(unsigned char,D2UnitStrc*,int,D2StatListStrc*);
void STATLIST_SetStatRemoveCallback(D2StatListStrc*,RemoveCallback); // 0x0000000140255AD0
D2ItemsTxt*ItemRow(unsigned char,unsigned); // 0x000000014025BCE0
void STATES_ToggleState(D2UnitStrc*,int,int); // 0x000000014029D1C0
int Formula(unsigned char,D2UnitStrc*,void*,unsigned); // 0x00000001402C1D60
void DeleteEvent(D2GameStrc*,UnitEvent*); // 0x0000000140335020
void Event(D2GameStrc*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x0000000140336310
unsigned char MONSTERMODE_GetHpPercent128(D2UnitStrc*); // 0x0000000140384110
void SUNITMSG_QueueLifeUpdate(D2UnitStrc*,unsigned char); // 0x00000001403BABA0
void SKILLS_RemoveStateAndRefreshPassives(unsigned char,D2UnitStrc*,int,D2StatListStrc*); // 0x00000001403AEE60
int SKILLS_SharePotionLifeWithBloodGolem(D2GameStrc*,D2UnitStrc*,int); // 0x0000000140461AE0
// All notification, expiry, callback and formula APIs above remain opaque unchanged.
__forceinline Tables*TablesFor(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline D2ItemStatCostTxt*GetStatRecord(unsigned char v,int stat){if(stat<0)return nullptr;if(stat>=TablesFor(v)->statCount)return nullptr;return StatCost(v,stat);}
__forceinline int GAME_GetUnitTypeOrInvalid(D2UnitStrc*u){return u?u->dwUnitType:6;}
__forceinline unsigned GAME_GetUnitGUID(D2UnitStrc*u){return u?u->id:~0u;}
__forceinline int STATLIST_GetListExpireFrame(D2StatListStrc*p){return p?(int)p->expiry:0;}
__forceinline void STATLIST_SetState(D2StatListStrc*p,int state){if(p)p->state=state;}
__forceinline void STATLIST_SetListExpireFrame(D2StatListStrc*p,int frame){if(p){if(frame>0)p->flags|=2;p->expiry=(float)frame;}}
__forceinline int BaseStat(unsigned char v,D2StatListStrc*p,int stat){auto r=StatCost(v,stat);return r?GetBase(p,stat<<16,r):0;}
__forceinline void D2GAME_EVENTS_Delete(D2GameStrc*g,D2UnitStrc*u,int type,int){if(!u)return;auto e=u->events;while(e){auto next=e->next;if(e->type==type)DeleteEvent(g,e);e=next;}}
__forceinline void EVENT_SetEvent(D2GameStrc*g,D2UnitStrc*u,int type,unsigned frame,int a,int b){Event(g,u,type,frame,nullptr,a,b,0);}
__forceinline int DATATBLS_ApplyRatio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return int((long long)multiplier*value/divisor);return int(unsigned(multiplier)*unsigned(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return int((long long)multiplier*value/divisor);return int(unsigned(value)*unsigned(multiplier/divisor));}return int(unsigned(multiplier)*unsigned(value))/divisor;}

// 0x00000001403C4BE0
int SKILLITEM_pSpell05_RejuvPotion(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2UnitStrc* pTarget, int nX, int nY, int nSkillId)
{
    D2ItemsTxt* pItemsTxtRecord = ItemRow(pGame->version,!pItem ? -1 : pItem->dwClassId);
    if (!pItemsTxtRecord)
    {
        return 0;
    }

    const int nLength = Formula(pGame->version,pUnit,pItem, pItemsTxtRecord->dwLen);
    const int nState = pItemsTxtRecord->wState;

    D2StatListStrc* pStatList = 0;
    int nRemainingDuration = 0;
    if (nLength > 0)
    {
        if (nState <= 0 || nState >= TablesFor(pGame->version)->stateCount)
        {
            return 0;
        }

        pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nState);
        if (pStatList)
        {
            nRemainingDuration = STATLIST_GetListExpireFrame(pStatList) - pGame->dwGameFrame;
        }
    }

    int nResult = 0;
    int bAffectsHitpoints = 0;

    for (int i = 0; i < 3; ++i)
    {
        const int nStatId = pItemsTxtRecord->wStat[i];
        D2ItemStatCostTxt* pItemStatCostTxtRecord = GetStatRecord(pGame->version,nStatId);
        if (pItemStatCostTxtRecord && pItemStatCostTxtRecord->wMaxStat < TablesFor(pGame->version)->statCount)
        {
            const int nPercentage = Formula(pGame->version,pUnit,pItem, pItemsTxtRecord->dwCalc[i]);
            if (nPercentage > 0)
            {
                const int nMaxValue = STATLIST_UnitGetStatValue(pUnit, pItemStatCostTxtRecord->wMaxStat, 0);
                int nAddValue = DATATBLS_ApplyRatio(nMaxValue, nPercentage, 100);
                if (nPercentage == 100)
                {
                    nAddValue = nMaxValue;
                }

                switch (nStatId)
                {
                case 6:
                    bAffectsHitpoints = 1;
                case 74:
                    if (!GAME_GetUnitTypeOrInvalid(pUnit))
                    {
                        nAddValue = SKILLS_SharePotionLifeWithBloodGolem(pGame, pUnit, nAddValue);
                    }
                    break;
                }

                if (nLength <= 0)
                {
                    const int nOldValue = STATLIST_UnitGetStatValue(pUnit, nStatId, 0);
                    if (nOldValue + nAddValue > nMaxValue)
                    {
                        nAddValue = nMaxValue - nOldValue;
                    }

                    AddStat(pUnit,nStatId,nAddValue);
                    nResult = 1;
                }
                else
                {
                    const int nExpireFrame = pGame->dwGameFrame + nRemainingDuration + nLength;
                    if (!pStatList)
                    {
                        pStatList = AllocateList(2, nExpireFrame, GAME_GetUnitTypeOrInvalid(pUnit), GAME_GetUnitGUID(pUnit));
                        if (!pStatList)
                        {
                            continue;
                        }

                        STATLIST_SetState(pStatList, nState);
                        STATES_ToggleState(pUnit, nState, 1);

                        if (GAME_GetUnitTypeOrInvalid(pUnit))
                        {
                            D2GAME_EVENTS_Delete(pGame, pUnit, 3, 0);
                            EVENT_SetEvent(pGame, pUnit, 3, pGame->dwGameFrame + 1, 0, 0);
                        }

                        STATLIST_SetStatRemoveCallback(pStatList, SKILLS_RemoveStateAndRefreshPassives);
                        D2COMMON_10475_PostStatToStatList(pUnit, pStatList, 1);
                    }

                    STATLIST_SetListExpireFrame(pStatList, nExpireFrame);

                    const int nTimeDependentValue = nAddValue + nRemainingDuration * BaseStat(pGame->version,pStatList,nStatId);
                    if (!i)
                    {
                        EVENT_SetEvent(pGame, pUnit, 12, nExpireFrame, 0, 0);
                    }

                    if (nRemainingDuration + nLength > 0)
                    {
                        SetStat(pGame->version,pStatList, nStatId, nTimeDependentValue / (nRemainingDuration + nLength), 0);
                    }

                    nResult = 1;
                }
            }
        }
    }

    if (bAffectsHitpoints && pUnit && pUnit->dwUnitType == 0)
    {
        const unsigned char nNewSentHpPct = MONSTERMODE_GetHpPercent128(pUnit);
        SUNITMSG_QueueLifeUpdate(pUnit, nNewSentHpPct);
        STATLIST_SetUnitStat(pUnit, 352, nNewSentHpPct, 0);
    }

    return nResult;
}

