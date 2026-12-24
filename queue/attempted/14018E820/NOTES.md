
## 2r-lanes0406-esk (esk), 2026-12-24 05:44:36Z

# Bounce full-source bounded negative

Complete primary Client/SKILLS/SkillsBar.cpp421..452 and source-positive current UpdateLeap1D10B0 independently prove four inputs(Unit*,Skill*,x,y). Fresh target. Claim exit0 and separate own JSON verified before writes/compile. Current local change replaces target lookup with cached Skill coordinates18/1C (both guarded), then computes2*x-originX/2*y-originY. All five direct API roles MATCHED and opaque; no unknown/protected/network/loader bodies.

Full primary helper hierarchy: Path1216/1388/1400/1503/1896; Unknown0064FAD0.cpp800; Dungeon1142/Drlg1037; Units1352. Actual current sequence frame mirrors4C/50 and count64. Four retail assert sites preserved. No extra legacy-only checks. Supplied modern frame getter/setter read from refs/d2r93847/unpaired/1403494C0.cpp and14034D8C0.cpp, without copying#line. Frame setter uses actual unsigned wrapping left shift.

Two full bodies589raw/561norm then584raw/556norm vs554. Restoring full primary town switch removed bitmap lowering. Modern full frame getter/setter still folds to ANDFFFFFF00+ADD100; native SAR8/INC/SHL8. Remaining operational differences only that frame sequence plus RSI-home save timing around X/Y snapshots. Four stock FOG message-LEA drops account28B. Stock equiv REFUSED2ours/3native instructions; NOT EQUAL, no submission. No flag/checker/alignment/RA steering. Preferred complete source follows.

#include "D2Assert.h"
struct Level { char unknown00[0x1F8]; int levelId; };
struct RoomEx { char unknown00[0x90]; Level* level; };
struct Room { char unknown00[0x18]; RoomEx* roomEx; };
struct PathPoint { unsigned x, y; };
struct Path
{
 PathPoint current; char unknown08[8]; unsigned short targetX,targetY;
 char unknown14[0x34]; unsigned flags; int moveFlags,type,previousType;
 char unknown58[0x18]; void* target; char unknown78[0x28];
 int velocity,previousVelocity; char unknownA8[0x14];
 unsigned char distance,maximumDistance,unknownBE,step;
 char unknownC0[4]; int directionOffset;
};
struct Unit
{
 int type; char unknown04[0x34]; Path* path; char unknown40[0xC];
 unsigned sequenceFrame,mirroredFrame; char unknown54[0x10]; int frameCountPrecise;
};
struct Skill {char unknown00[0x14];unsigned flags;int targetX,targetY;};
void sub_0000000140226090(Unit* unit,int enabled); // 0x0000000140226090
void sub_0000000140244BB0(Path* path,PathPoint point,Room* hint); // 0x0000000140244BB0
Room* UNITS_GetRoom(Unit* unit); // 0x0000000140237CA0
Room* COLLISION_GetRoomBySubTileCoordinates(Room* room,int x,int y); // 0x0000000140255D60
int sub_0000000140185B70(Unit* unit,void* path); // 0x0000000140185B70
// Units.cpp dynamic path accessor, retaining its two retail checks.
inline Path* GetDynamicPath(Unit* unit)
{
 D2_ASSERT(unit);D2_ASSERT(unit->type!=5);return unit->path;
}
// Units.cpp1352; current client mirrors the sequence frame.
inline void SetAnimationFrame(Unit* unit,int frame)
{
 D2_ASSERT(unit);unit->sequenceFrame=(frame<<8)+(unit->sequenceFrame&255);
 unit->mirroredFrame=unit->sequenceFrame;
}
// Unknown_0064FAD0.cpp800 and verified current RecacheRoomAtCoord.
inline void RecacheRoom(Path* path)
{
 PathPoint point={(path->current.x&0xFFFF0000u)+0x8000,(path->current.y&0xFFFF0000u)+0x8000};
 sub_0000000140244BB0(path,point,nullptr);
}
// Dungeon.cpp1142 / DRLG_IsTownLevel, current RoomEx/Level views.
inline bool IsTown(Room* room)
{
 if(!room)return false;
 int id=room->roomEx->level->levelId;
 switch(id){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}
}
// Path.cpp1216 and1896, constant leap path type eleven.
inline void SetTarget(Path* path,unsigned short x,unsigned short y)
{
 if(path){path->targetX=x;path->targetY=y;path->target=nullptr;}
}
inline void SetLeapType(Path* path)
{
 const unsigned typeFlags=0x1E604;
 if(!(path->flags&0x4000))path->previousType=path->type;
 if(!(path->flags&0x10000))path->previousVelocity=path->velocity;
 path->type=11;path->flags=typeFlags|(path->flags&0xFFF800FFu);path->directionOffset=0;
 D2_ASSERT(path->previousType!=11);D2_ASSERT(path->previousType!=8);
}
inline int GetFrameCount(const Unit* unit){D2_ASSERT(unit);return unit->frameCountPrecise>>8;}
inline void SetFrameCount(Unit* unit,int frames){D2_ASSERT(unit);unit->frameCountPrecise=static_cast<int>(static_cast<unsigned>(frames)<<8);}
// SkillsBar.cpp421..452. Modern parameters cache the bounce origin;
// old target lookup is replaced by coordinate guards and 2*x-origin.
// 0x000000014018E820
void SKILLSBAR_LeapBounceFromTarget(Unit* unit,Skill* skill,int x,int y)
{
 Path* path=GetDynamicPath(unit);
 if(!path||!skill)return;
 int originX=skill->targetX;if(!originX)return;
 int originY=skill->targetY;if(!originY)return;
 skill->flags=1;
 x=2*x-originX;y=2*y-originY;
 SetAnimationFrame(unit,12);
 SetFrameCount(unit,GetFrameCount(unit)+1);
 sub_0000000140226090(unit,0);
 RecacheRoom(path);
 path->maximumDistance=5;path->distance=5;path->step=0;path->target=nullptr;
 Room* room=COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(unit),x,y);
 if(!room||!IsTown(room))
 {
  SetTarget(path,x,y);SetLeapType(path);path->distance=5;
  sub_0000000140185B70(unit,path);
 }
}
