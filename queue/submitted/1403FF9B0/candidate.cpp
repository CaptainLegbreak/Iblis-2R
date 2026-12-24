// iblis: std:c++17
#include "D2Assert.h"
#include <cstring>
#include <new>
extern "C" float ceilf(float); // 0x00000001415A72F8
struct Unit;struct StatList;
struct D2CorpseEntry
{
    int nType;
    short nMonster;
    unsigned int nUnitId;
    unsigned int nCount;
    D2CorpseEntry() : nType(-1), nMonster(-1), nUnitId(~0u), nCount(1) {}
};
inline D2CorpseEntry* MoveRange(D2CorpseEntry* pFirst, D2CorpseEntry* pLast, D2CorpseEntry* pTo)
{
    const unsigned long long nCount = pLast - pFirst;
    memmove(pTo, pFirst, nCount * sizeof(D2CorpseEntry));
    return pTo + nCount;
}
struct D2CorpseVector
{
    D2CorpseEntry* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    D2CorpseEntry* begin() { return pData; }
    D2CorpseEntry* end() { return nSize + pData; }
    D2CorpseEntry* Find(int nType, int nUnitId)
    {
        D2CorpseEntry* pEntry = begin();
        D2CorpseEntry* pLast = end();
        while (pEntry != pLast && (pEntry->nType != nType || pEntry->nUnitId != nUnitId))
            ++pEntry;
        return pEntry;
    }
    void erase(D2CorpseEntry* pEntry)
    {
        D2CorpseEntry* pNext = pEntry + 1;
        memmove(pEntry, pNext, (pData + nSize - pNext) * sizeof(D2CorpseEntry));
        --nSize;
    }
};
struct D2LevelEvent { char pad000[0x2F8]; D2CorpseVector tEntries; };
struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0xA6];D2LevelEvent*events[1];char pad1D8[0x2058];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x18];Room*room;char pad28[0x20];unsigned flags;char pad4C[0xC];int kind;char pad5C[0xC];unsigned short collided;char pad6A[6];Unit*target;char pad78[0x28];int count;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0xA];short hitSub;char pad48[0x10];short overlay;char pad5A[2];int param[5];int hitPar[12];char padA0[0xC];unsigned hitCalc;char padB0[8];unsigned char elements;char padB9[0x17];unsigned hitFlags;unsigned short result;char padD6[0x87];unsigned char period;};
struct Skill{char pad[0x70];unsigned auraFilter;char pad74[0x10];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
inline unsigned ClassId(Unit*u){if(!u)return 0xFFFFFFFF;return u->classId;}
inline int SkillId(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Frames(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}return 0;}
inline int Elapsed(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;const int frames=Frames(u);return data->total-frames;}return 0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}

inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->path)return u->path->y;return 0;}}
struct DrlgLevel { char pad000[0x1F8]; int nLevelId; };
struct DrlgRoom { char pad00[0x90]; DrlgLevel* pLevel; };
struct Room { char pad00[0x18]; DrlgRoom* pDrlgRoom; };
struct D2DataTablesStrc { char p000[0xF98]; int nMonStats; char pF9C[0x4EC]; int nLevels; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
Room* UNITS_GetRoom(Unit* pUnit);   // 0x000000014027EBF0
struct D2DynamicPathStrc;
void sub_000000014026CC80(D2DynamicPathStrc* pPath, int nFlags);   // 0x000000014026CC80
bool sub_00000001403DEA40(Game* pGame, int nX, int nY, short nMonster, int nCount, Room* pRoom);   // 0x00000001403DEA40
struct Object_1403DDAC0;
int sub_00000001403DDAC0(Object_1403DDAC0* pThis);   // 0x00000001403DDAC0
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, Unit* pMissile, Unit* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x00000001402C1B20

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
inline int Step(Unit* u)
{
    if (!u || u->type != 3)
        return 0;
    MissileData* pData = u->data;
    if (!pData)
        return 0;
    int* pStep = &pData->step;
    return pStep ? *pStep : 0;
}
inline int LevelId(Room* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}

inline D2CorpseEntry* FindUnit(D2CorpseEntry* pFirst, D2CorpseEntry* pLast, int nType, int nUnitId)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nType == nType && pFirst->nUnitId == nUnitId)
            break;
    }
    return pFirst;
}
template <class F> inline D2CorpseEntry* FindIf(D2CorpseEntry* pFirst, D2CorpseEntry* pLast, F fnTest)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (fnTest(*pFirst))
            break;
    }
    return pFirst;
}

// A missile that carries a monster: places what the level's event holds for it, or what its record's formula names.
// 0x00000001403FF9B0
int sub_00000001403FF9B0(Game* pGame, Unit* pMissile, Unit* pTarget)
{
    Room* pRoom = UNITS_GetRoom(pMissile);
    const int nLevelId = LevelId(pRoom);
    if (nLevelId > 0)
    {
        const D2DataTablesStrc* pTables = GetTables(pGame->version);
        if (nLevelId < pTables->nLevels)
        {
            const int nX = X(pMissile);
            const int nY = Y(pMissile);
            const int nEventLevel = Step(pMissile);
            if (nEventLevel > 0 && nEventLevel < pTables->nLevels)
            {
                D2LevelEvent* pEvent = pGame->events[nEventLevel];
                if (pEvent)
                {
                    const int nUnitId = pMissile->id;
                    D2CorpseEntry* const& pEnd = pEvent->tEntries.end();
                    D2CorpseEntry* const& pEntry = FindUnit(pEvent->tEntries.begin(), pEnd, 3, nUnitId);
                    if (pEntry != pEnd)
                    {
                        const short nMonster = pEntry->nMonster;
                        const int nCount = pEntry->nCount;
                        if (nMonster > -1 && nMonster < pTables->nMonStats)
                        {
                            if (pMissile->path)
                                sub_000000014026CC80(reinterpret_cast<D2DynamicPathStrc*>(pMissile->path), 0);
                            if (nEventLevel == nLevelId && sub_00000001403DEA40(pGame, nX, nY, nMonster, nCount, pRoom))
                            {
                                pEvent->tEntries.erase(pEntry);
                            }
                            else
                            {
                                *pEntry = D2CorpseEntry();
                                pEntry->nType = 1;
                                pEntry->nMonster = nMonster;
                                pEntry->nCount = nCount;
                            }
                        }
                    }
                }
                return 1;
            }
            const Record_1400DD730* pMissilesTxt = sub_00000001400DD730(pGame->version, pMissile->classId);
            if (!pMissilesTxt || pMissilesTxt->hitCalc == -1)
                return 1;
            const short nMonster = MISSILE_EvaluateMissileFormula(pGame->version, pMissile, Owner(pGame, pMissile), pMissilesTxt->hitCalc, pMissile->classId, Level(pMissile));
            int nCount = pMissilesTxt->hitPar[2];
            if (nCount <= 0)
                nCount = sub_00000001403DDAC0(reinterpret_cast<Object_1403DDAC0*>(pGame));
            if (nMonster > 0)
                sub_00000001403DEA40(pGame, nX, nY, nMonster, nCount, pRoom);
        }
    }
    return 1;
}

