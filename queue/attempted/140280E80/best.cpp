#include "D2Assert.h"
struct PointU_14028BD30 {unsigned x,y;};
struct PointI_14028BD30 {int x,y;};
struct Mover_14026C0B0;
struct Unit_14026C0B0 {int nUnitType;char pad4[0x34];Mover_14026C0B0* path;};
struct Mover_14026C0B0 {PointU_14028BD30 current;};
void sub_000000014028BD30(PointU_14028BD30,PointU_14028BD30,PointI_14028BD30*,unsigned*); // 0x000000014028BD30
void sub_000000014026C0B0(Mover_14026C0B0*,float); // 0x000000014026C0B0
// 0x0000000140280E80
void sub_0000000140280E80(Unit_14026C0B0* unit,int x,int y) {
 D2_ASSERT(unit);D2_ASSERT(unit->nUnitType!=5);
 auto path=unit->path;
 if(path) {
  PointU_14028BD30 target{(static_cast<unsigned>(x)<<16)+0x8000u,(static_cast<unsigned>(y)<<16)+0x8000u};
  PointI_14028BD30 step;unsigned direction;
  sub_000000014028BD30(path->current,target,&step,&direction);
  // The verified producer wraps direction to0..63, so the byte conversion preserves its value.
  sub_000000014026C0B0(path,static_cast<float>(static_cast<unsigned char>(direction)));
 }
}
