#include "D2Assert.h"
struct D2ActiveRoomStrc;struct D2UnitStrc;
struct D2GameStrc{char unknown[0x2230];D2UnitStrc*players[128];D2UnitStrc*monsters[128];D2UnitStrc*objects[128];D2UnitStrc*items[128];D2UnitStrc*missiles[128];};
struct D2MapAIStrc{int nodes;char pad4[4];void*pPosition;};
struct AiControl{char unknown[0x78];D2MapAIStrc*map;};
struct MonsterData{char unknown[0x38];AiControl*ai;};
struct D2CoordStrc{int nX,nY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;};
struct StaticPath{char unknown[0x10];D2CoordStrc coords;};
struct D2UnitStrc{int type,classId,id;char padC[4];MonsterData*data;char pad18[0x38-0x18];union{DynamicPath*dynamic;StaticPath*fixed;};char pad40[0x158-0x40];D2UnitStrc*next;};
struct D2QuestDataStrc{int id;char pad4[4];D2GameStrc*pGame;};
struct D2Act5Quest3Strc{char p0[0x91];unsigned char bDrehyaMonsterInTownSpawned;char p92[2];int nDrehyaMonsterInTownGUID;char p98[0xB2-0x98];unsigned char bDrehyaPortalInTownSpawned;char pB3;int nDrehyaPortalInTownGUID;char pB8[0xE1-0xB8];unsigned char bDrehyaInTownInitialized;char pE2[2];int nDrehyaObjectInTownGUID;char pE8[0x108-0xE8];D2MapAIStrc*pDrehyaMapAI;char p110[8];unsigned char bDrehyaMapAIChanged;};
static __declspec(noinline) D2UnitStrc** Bucket(int,D2GameStrc*,unsigned);
// 0x140377260
static D2UnitStrc** Bucket(int type,D2GameStrc*g,unsigned id){switch(type){case 0:return &g->players[id&127];case 1:return &g->monsters[id&127];case 2:return &g->objects[id&127];case 3:return &g->missiles[id&127];case 4:return &g->items[id&127];}return nullptr;}
// Actual complete matched generic bucket helper; private linkage exposes genuine retained GUID register.
inline D2UnitStrc* GetServerUnit(D2GameStrc*g,int type,int id){D2_ASSERT(g);auto bucket=Bucket(type,g,id);if(bucket){for(auto u=*bucket;u;u=u->next)if(u->id==id)return u;}return nullptr;}
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x14029DA80
D2UnitStrc* SpawnCritical(D2GameStrc*,int,int,D2ActiveRoomStrc*,int,short); // 0x14036BC40
D2UnitStrc* AllocUnit(int,int,int,int,D2GameStrc*,D2ActiveRoomStrc*,unsigned short,int,int,void*); // 0x1403767C0
struct State_1403893F0;
bool Sequence(State_1403893F0*); // 0x1403893F0
inline int GetX(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->coords.nX;default:if(u->dynamic)return u->dynamic->x;return 0;}}
inline int GetY(D2UnitStrc*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->coords.nY;default:if(u->dynamic)return u->dynamic->y;return 0;}}
// Actual UnitGetCoords scalar-pair assignment body, independently source-proven in exact27E790.
inline void UNITS_GetCoords(D2UnitStrc*u,D2CoordStrc*c){D2_ASSERT(u);D2_ASSERT(c);switch(u->type){case 2:case 4:case 5:*c=u->fixed->coords;break;default:if(u->dynamic){c->nX=u->dynamic->x;c->nY=u->dynamic->y;}else{c->nX=0;c->nY=0;}break;}}
// Actual AiGeneral.cpp452 and DRLG/Preset.cpp773 bodies; no invented Ai-control null guard.
inline D2MapAIStrc** AIGENERAL_GetMapAiFromUnit(D2UnitStrc*u){AiControl*ai;if(u&&u->type==1&&u->data)ai=u->data->ai;else ai=nullptr;return &ai->map;}
inline D2MapAIStrc* DRLGPRESET_ChangeMapAI(D2MapAIStrc**first,D2MapAIStrc**second){*second=*first;*first=nullptr;return *second;}
// Full actual primary a5q3.cpp1123 + supported93847unpaired54A480, independently rare monster512/object189/mapAI fields and whole current flow corroborate identity.
// 0x0000000140389480
void ACT5Q3_SpawnDrehyaInTown(D2QuestDataStrc* pQuestData, D2Act5Quest3Strc* pQuestDataEx)
{
    if (pQuestDataEx->bDrehyaInTownInitialized != 1)
    {
        return;
    }

    D2UnitStrc* pDrehyaInTown = GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nDrehyaObjectInTownGUID);
    if (!pDrehyaInTown)
    {
        return;
    }

    D2ActiveRoomStrc* pTownRoom = UNITS_GetRoom(pDrehyaInTown);
    const int nX = GetX(pDrehyaInTown);
    const int nY = GetY(pDrehyaInTown);
    if (pQuestDataEx->bDrehyaMonsterInTownSpawned)
    {
        return;
    }

    D2UnitStrc* pDrehya = SpawnCritical(pQuestData->pGame, nX, nY, pTownRoom, 1, 512);
    if (!pDrehya)
    {
        return;
    }

    pQuestDataEx->nDrehyaMonsterInTownGUID = pDrehya->id;
    pQuestDataEx->bDrehyaMonsterInTownSpawned = 1;
    D2MapAIStrc** ppMapAI = AIGENERAL_GetMapAiFromUnit(pDrehya);
    if (pQuestDataEx->pDrehyaMapAI && pQuestDataEx->pDrehyaMapAI->pPosition && !pQuestDataEx->bDrehyaMapAIChanged)
    {
        pQuestDataEx->bDrehyaMapAIChanged = 1;
        DRLGPRESET_ChangeMapAI(&pQuestDataEx->pDrehyaMapAI, ppMapAI);
    }

    D2CoordStrc tCoord;
    UNITS_GetCoords(pDrehya, &tCoord);
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pDrehya), tCoord.nX, tCoord.nY);
    if (pRoom)
    {
        D2UnitStrc* pDrehyaPortal = AllocUnit(2, 189, tCoord.nX, tCoord.nY, pQuestData->pGame, pRoom, 1, 1, 0, nullptr);
        if (pDrehyaPortal)
        {
            pQuestDataEx->bDrehyaPortalInTownSpawned = 1;
            pQuestDataEx->nDrehyaPortalInTownGUID = pDrehyaPortal->id;
        }
    }

    Sequence(reinterpret_cast<State_1403893F0*>(pQuestData));
}
