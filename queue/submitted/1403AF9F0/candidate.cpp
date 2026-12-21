#include <cstddef>
struct Game;struct Unit_1402CAF80;
struct MissileParams {unsigned flags;Unit_1402CAF80* owner;Unit_1402CAF80* origin;Unit_1402CAF80* target;int missileId,x,y,targetX,targetY,gfx,velocity,skillId,skillLevel;char unknown44[0x24];int nArg5;char unknown6C[0x2c];};
static_assert(sizeof(MissileParams)==0x98,"retail parameter extent");
static_assert(offsetof(MissileParams,nArg5)==0x68,"retail added scalar offset");
void sub_00000001403B4750(Game*,Unit_1402CAF80*,int*,int*); // 0x00000001403B4750
// iblis: differs local forward declarations use the unit's own Game/Unit names; the prototype is the same shape
int sub_00000001402CAF80(Unit_1402CAF80*,int,int); // 0x00000001402CAF80
Unit_1402CAF80* sub_0000000140407790(Game*,MissileParams*); // 0x0000000140407790
// iblis: differs local forward declarations use the unit's own Game/MissileParams names; the prototype is the same shape
// D2GAME_CreateMissile, Codex0056EDE0, retail extended152-byte parameter block and added scalar at+68.
// 0x00000001403AF9F0
Unit_1402CAF80* sub_00000001403AF9F0(Game* game,Unit_1402CAF80* unit,int skill,int level,int arg5,int missile,int x,int y){if(!unit)return nullptr;if(!x&&!y){sub_00000001403B4750(game,unit,&x,&y);if(!x&&!y)return nullptr;}int targetX=x,targetY=y;if((unsigned)sub_00000001402CAF80(unit,targetX,targetY)>100)return nullptr;MissileParams params={};params.flags=1;params.owner=unit;params.nArg5=arg5;params.missileId=missile;params.x=targetX;params.y=targetY;params.skillId=skill;params.skillLevel=level;return sub_0000000140407790(game,&params);}
