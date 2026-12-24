#include "D2Assert.h"
struct PointU_140244D00 {unsigned x,y;};
struct PointI_140244D00 {int x,y;};
struct Mover_140225230;
struct Unit_140225230 {int nUnitType;char pad4[0x34];Mover_140225230* path;};
struct Mover_140225230 {PointU_140244D00 current;};
void sub_0000000140244D00(PointU_140244D00,PointU_140244D00,PointI_140244D00*,unsigned*); // 0x0000000140244D00
void sub_0000000140225230(Mover_140225230*,float); // 0x0000000140225230
// 0x0000000140239EE0
void sub_0000000140239EE0(Unit_140225230* unit,int x,int y) {
 D2_ASSERT(unit);D2_ASSERT(unit->nUnitType!=5);
 auto path=unit->path;
 if(path) {
  PointU_140244D00 target{(static_cast<unsigned>(x)<<16)+0x8000u,(static_cast<unsigned>(y)<<16)+0x8000u};
  PointI_140244D00 step;unsigned direction;
  sub_0000000140244D00(path->current,target,&step,&direction);
  // The verified producer wraps direction to0..63, so the byte conversion preserves its value.
  sub_0000000140225230(path,static_cast<float>(static_cast<unsigned char>(direction)));
 }
}
