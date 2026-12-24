#include "D2Assert.h"
// Complete AiUtil1662 FindAiTarget with current six inputs and known helper hierarchy.
struct D2UnitStrc;struct D2TargetNodeStrc {D2UnitStrc*hUnit;D2TargetNodeStrc*previous;D2TargetNodeStrc*pNext;};
struct D2GameStrc {char prefix[0x21E0];D2TargetNodeStrc*pTargetNodes[10];};
struct D2RoomCoordListStrc {char prefix[0x24];int bRoomActive;};
struct D2MonStatsTxt {char prefix[0x8D];unsigned char nAiDist[3];};
struct MonsterData {D2MonStatsTxt*pMonstatsTxt;char gap8[0x60];D2RoomCoordListStrc*pVision;};
struct Path {unsigned short fractionX,x,fractionY,y;char gap8[8];int staticX,staticY;};
struct D2UnitStrc {int dwUnitType,dwClassId,id,mode;MonsterData*pMonsterData;unsigned char nAct;char gap19[0x38-0x19];Path*path;char gap40[0x124-0x40];unsigned flags,flagsEx;};
struct D2AiControlStrc {char prefix[0x38];unsigned short nAiFlags;};
struct Level {char prefix[0x1F8];int id;};
struct D2RoomStrc_1402E72C0 {char prefix[0x50];unsigned flags;char gap54[0x20];int type;char gap78[0x18];Level*level;};
struct D2ActiveRoomStrc {char prefix[0x18];D2RoomStrc_1402E72C0*extra;};
struct D2LogicalSubsetStrc {char prefix[0x28];int index;};
// 112-byte argument extent independently established by exact413680. Unknown bytes untouched.
struct D2AiTargetArgsStrc {D2UnitStrc*pTarget;D2UnitStrc*alternative;void*unknown10;int nDistance,alternativeDistance,maxDistance,unknown24,area,unknown2C;bool collision;char unknown31[0x3F];};
static_assert(sizeof(D2AiTargetArgsStrc)==0x70,"known callback argument extent");
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
int Alignment(D2UnitStrc*); // 0x0000000140255080
int Collision(D2UnitStrc*,D2UnitStrc*,int); // 0x0000000140282EB0
int Melee(D2UnitStrc*,D2UnitStrc*,int,int*); // 0x0000000140283680
D2ActiveRoomStrc*Lookup(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
D2LogicalSubsetStrc*FindCoord(D2RoomStrc_1402E72C0*,int,int); // 0x00000001402E72C0
int Distance(D2UnitStrc*,int,int); // 0x0000000140413360
int Alternative(D2GameStrc*,D2UnitStrc*,D2UnitStrc**,int*,D2UnitStrc*,int); // 0x0000000140413680
int Resolve(D2GameStrc*,D2UnitStrc*,int,int,D2UnitStrc**,int*); // 0x0000000140413860
D2UnitStrc*Search(D2GameStrc*,D2UnitStrc*,D2AiTargetArgsStrc*,void*,int); // 0x0000000140414A50
static __forceinline int PathX(Path*p){D2_ASSERT(p);return p->x;}
static __forceinline int PathY(Path*p){D2_ASSERT(p);return p->y;}
static __forceinline int X(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->path->staticX;default:return u->path?PathX(u->path):0;}}
static __forceinline int Y(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->path->staticY;default:return u->path?PathY(u->path):0;}}
static __forceinline unsigned char Act(D2UnitStrc*u){D2_ASSERT(u);return u->nAct;}
static __forceinline int LOS(D2ActiveRoomStrc*r){if(!r)return 0;auto e=r->extra;switch(e->type){case 1:return 1;case 2:return e->flags&0x80000;}return 0;}
static __forceinline int Town(D2ActiveRoomStrc*r){if(!r)return 0;int id=r->extra->level->id;return id==1||id==40||id==75||id==103||id==109;}
static __forceinline int Check(D2AiControlStrc*a,unsigned short mask){if(a->nAiFlags&mask)return 1;return 0;}
static __forceinline void Toggle(D2AiControlStrc*a,unsigned short mask,int set){if(set)a->nAiFlags|=mask;else a->nAiFlags&=~mask;}
static __forceinline D2RoomCoordListStrc*Vision(D2UnitStrc*u){if(u&&u->dwUnitType==1){if(u->pMonsterData)return u->pMonsterData->pVision;return nullptr;}return nullptr;}
static __forceinline int Dead(D2UnitStrc*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->dwUnitType){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return(u->flagsEx&0x4000000)!=0;}}
static __forceinline int CoordIndex(D2ActiveRoomStrc*r,int x,int y){auto room=Lookup(r,x,y);if(!room)return 0;auto coord=FindCoord(room->extra,x/5,y/5);return coord?coord->index:-1;}
// 0x0000000140414D20
D2UnitStrc*sub_0000000140414D20(D2GameStrc*pGame,D2UnitStrc*pUnit,void*control,int*pDistance,void*combat,unsigned char difficulty){
 auto pAiControl=(D2AiControlStrc*)control;auto pCombat=(int*)combat;

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    D2RoomCoordListStrc* pVision = 0;
    int nOldVisionToggle = 0;
    int bCheckCollision;
    int bHadFlag = Check(pAiControl, 0x40);
    if (bHadFlag)
    {
        bCheckCollision = 1;
    }
    else if (LOS(pRoom))
        bCheckCollision = 0;
    else
    {
        bCheckCollision = !Check(pAiControl, 8);
        const int nType = pUnit ? pUnit->dwUnitType : 6;
        if (nType == 1)
        {
            pVision = Vision(pUnit);
            if (bCheckCollision && pVision)
            {
                nOldVisionToggle = pVision->bRoomActive;
                bCheckCollision = nOldVisionToggle == 0;
            }
        }
    }
    if (bCheckCollision && bHadFlag)
        Toggle(pAiControl, 0x40, 0);

    D2UnitStrc* pTarget = 0;
    int nDistance;
    unsigned int nMinDistance = 0x7FFFFFFF;
    if (!Resolve(pGame,pUnit,bCheckCollision,0,&pTarget,&nDistance))
    {
        if (Alignment(pUnit) == 0)
        {
            D2TargetNodeStrc** ppNode = pGame->pTargetNodes;
            D2TargetNodeStrc* pNode = *ppNode;
            pTarget = 0;
            nDistance = 35;
            D2MonStatsTxt* pMonStats = 0;
            if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
                pMonStats = (D2MonStatsTxt*)pUnit->pMonsterData->pMonstatsTxt;
            if (pMonStats)
            {
                unsigned char nThreat = pMonStats->nAiDist[difficulty];
                if (nThreat)
                    nDistance = nThreat;
            }
            const unsigned char nAct = Act(pUnit);
            const int nX = X(pUnit);
            const int nY = Y(pUnit);
            for (int i = 0; i < 8; ++i)
            {
                if (pNode)
                {
                    D2UnitStrc* pCurrent = pNode->hUnit;
                    D2_ASSERT(pCurrent && pCurrent->dwUnitType == 0, 0x5F6);
                    if (nAct == pCurrent->nAct && UNITS_GetRoom(pCurrent) && !Town(UNITS_GetRoom(pCurrent)))
                    {
                        unsigned int nCurrentDistance = (unsigned int)Distance(pCurrent, nX, nY);
                        if (nCurrentDistance < nMinDistance)
                            nMinDistance = nCurrentDistance;
                        if (nCurrentDistance < 55)
                        {
                            if (Dead(pCurrent))
                                nCurrentDistance = 0x7FFFFFFF;
                            for (;;)
                            {
                                if (nCurrentDistance < (unsigned int)nDistance && (!bCheckCollision || !Collision(pUnit, pCurrent, 4)))
                                {
                                    nDistance = nCurrentDistance;
                                    pTarget = pCurrent;
                                }
                                pNode = pNode->pNext;
                                if (!pNode)
                                    break;
                                pCurrent = pNode->hUnit;
                                nCurrentDistance = (unsigned int)Distance(pCurrent, nX, nY);
                            }
                        }
                    }
                }
                pNode = *++ppNode;
            }
            while (pNode)
            {
                D2UnitStrc* pCurrent = pNode->hUnit;
                D2_ASSERT(pCurrent);
                if (nAct == pCurrent->nAct)
                {
                    const unsigned int nCurrentDistance = (unsigned int)Distance(pCurrent, nX, nY);
                    if (nCurrentDistance < (unsigned int)nDistance && (!bCheckCollision || !Collision(pUnit, pCurrent, 4)))
                    {
                        nDistance = nCurrentDistance;
                        pTarget = pCurrent;
                    }
                }
                pNode = pNode->pNext;
            }
            pNode = ppNode[1];
            D2UnitStrc* pAlternative = 0;
            unsigned int nAlternativeDistance = 0x7FFFFFFF;
            while (pNode)
            {
                D2UnitStrc* pCurrent = pNode->hUnit;
                D2_ASSERT(pCurrent);
                if (nAct == pCurrent->nAct)
                {
                    const unsigned int nCurrentDistance = (unsigned int)Distance(pCurrent, nX, nY);
                    if (nCurrentDistance < nAlternativeDistance && (!bCheckCollision || !Collision(pUnit, pCurrent, 4)))
                    {
                        nAlternativeDistance = nCurrentDistance;
                        pAlternative = pCurrent;
                    }
                }
                pNode = pNode->pNext;
            }
            if (pAlternative && Alternative(pGame,pUnit,&pTarget,&nDistance,pAlternative,nAlternativeDistance))
            {
                pTarget = pAlternative;
                nDistance = nAlternativeDistance;
            }
        }
        else
        {
            const int nCollision = CoordIndex(pRoom, X(pUnit), Y(pUnit));
            D2AiTargetArgsStrc arg;
            arg.pTarget = 0;
            arg.nDistance = 0x7FFFFFFF;
            arg.collision = bCheckCollision;
            arg.maxDistance = 35;
            arg.area = nCollision;
            arg.alternative = 0;
            arg.alternativeDistance = 0x7FFFFFFF;
            Search(pGame,pUnit,&arg,nullptr,4);
            if (arg.alternative && Alternative(pGame,pUnit,&arg.pTarget,&arg.nDistance,arg.alternative,arg.alternativeDistance))
            {
                pTarget = arg.alternative;
                nDistance = arg.alternativeDistance;
            }
            else
            {
                pTarget = arg.pTarget;
                nDistance = arg.nDistance;
            }
        }
    }
    if (!pTarget)
    {
        *pCombat = 0;
        *pDistance = nMinDistance;
        return 0;
    }
    if (Alignment(pUnit) != 2)
    {
        pAiControl->nAiFlags |= 8;
        if (pVision)
            pVision->bRoomActive = nOldVisionToggle == 0;
    }
    *pCombat = Melee(pUnit,pTarget,0,nullptr);
    *pDistance = nDistance;
    return pTarget;
}
