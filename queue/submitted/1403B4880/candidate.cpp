struct D2GameStrc;
struct Path{unsigned short unknown0,x,unknown4,y;};struct StaticPath{char gap[0x10];int x,y;};
struct D2UnitStrc{int dwUnitType;char gap4[0x34];union{Path*path;StaticPath*staticPath;};};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel,loops;char gap48[0x20];int castId;char gap6C[4];unsigned initMode,initArg;char gap78[0x20];};
static_assert(sizeof(D2MissileStrc)==152,"actual source-provedparameterextent");
D2UnitStrc*sub_0000000140407790(D2GameStrc*,D2MissileStrc*); // 0x140407790
inline int CLIENTS_GetUnitXInline(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int CLIENTS_GetUnitYInline(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
// FullprimarySkills3027 SKILLS_CreateMissileRing64actualoffsets. ExactUMODCold3D8DC0 provescurrenteightsemanticinputs; moderncontextDWORD68 retained betweenlevel/velocity. Known ordinary servermissilefactory remainsopaque, no downstreamimplementation.
// 0x1403B4880
void sub_00000001403B4880(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pOrigin, int nMissileId, int nSkillId, int nSkillLevel, int context, int nVelocity)
{
    static const int xOffsets[64] =
    {
        30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24,
        -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5,
        8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
    };

    static const int yOffsets[64] =
    {
        0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11,
        8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27,
        -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
    };

    D2MissileStrc missileParams = {};
    missileParams.flags = 3;
    missileParams.x = CLIENTS_GetUnitXInline(pOrigin);
    missileParams.y = CLIENTS_GetUnitYInline(pOrigin);
    missileParams.owner = pOwner;
    missileParams.missileId = nMissileId;
    missileParams.skillId = nSkillId;
    missileParams.skillLevel = nSkillLevel;
    missileParams.castId=context;

    if (nVelocity)
    {
        missileParams.flags |= 4;
        missileParams.velocity = nVelocity;
    }

    for (int i = 0; i < 64; ++i)
    {
        missileParams.targetX = xOffsets[i];
        missileParams.targetY = yOffsets[i];
        sub_0000000140407790(pGame, &missileParams);
    }
}