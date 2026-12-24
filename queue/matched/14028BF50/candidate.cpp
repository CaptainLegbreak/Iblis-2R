#include "D2Assert.h"
// Complete primary PATH_CheckCollisionsToNextPosition PathMisc277; independently MATCHEDLeap and exactClient prove modern Point-from second input and output third.
struct PathPoint_140260CF0{unsigned short nX,nY;};
struct Unit{unsigned type;};struct Room;
struct Path{unsigned short nFracX,nX,nFracY,nY;char gap8[0x18];Room*room;char gap28[0x18];Unit*unit;char gap48[8];unsigned type;char gap54[8];int pattern;char gap60[4];unsigned mask;char gap68[0x38];int velocity;};
int sub_0000000140244E60(Path*p,int normalize,int force);   // 0x0000000140244E60
// Full existing D2Common.h554 and primary277 call establish ordinary ComputeVelocityAndDirectionVectors role, int return ignored.
int sub_00000001402641F0(Room*,unsigned short,unsigned short,unsigned short*,unsigned short*,int,unsigned); // 0x00000001402641F0
// iblis: differs physical uint16-coordinate ABI view: complete source-known RayTrace immediately zero-extends DX/R8W, all seven inputs retained; existing int declarations pass same low coordinate bits.
// Non-original nullable type accessor preserves the primary null/type predicate and its separate player/monster comparisons. No helper parity claim.
inline unsigned Type(Unit*u){if(u)return u->type;return 6;}
// 0x000000014028BF50
int sub_000000014028BF50(Path*path,PathPoint_140260CF0 from,PathPoint_140260CF0*out){
// iblis: differs prior verified caller void ignored-return: complete primary returns actual collisiontrace result/zero; physical incoming three slots unchanged.
 D2_ASSERT(Type(path->unit)==0||Type(path->unit)==1);
 D2_ASSERT(path->type!=4);D2_ASSERT(out->nX!=0);D2_ASSERT(out->nY!=0);
 if(!path->velocity){out->nX=path->nX;out->nY=path->nY;return 0;}
 sub_0000000140244E60(path, 1, 1);
 if(!path->velocity){out->nX=path->nX;out->nY=path->nY;return 0;}
 return sub_00000001402641F0(path->room,from.nX,from.nY,&out->nX,&out->nY,path->pattern,path->mask);
}

