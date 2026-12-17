
## 2r-lanes0709-esk (esk), 2026-12-16 21:59:22

Actual Iblis-Codex PATH_SetType00648CF0. Latest raw315 normalized2878bytes (rawtoolscore1028), only three scratch-register roles flag/index/imagebase shifted versus native. Exact prefix flags/velocity preservation andfourasserts. OriginalCodex type-store beforeflags/offset producedinstruction-order/relocation-alignment error; D2Robserved order flagsAND,offsetload,flagsOR,offsetstore,type-store fixesallbut8registerbytes. Explicit localoffset versusdirectfieldassignment same8. Currentbest.cpp replacedwithlatestsource atsametoolrawscore toavoidstalefirstsource withworseinstructionorder; triescontainsboth receipts. No manualimagebase/typealiases added. Twoexternarrays constint at1728420/1728470, no data committed.

```cpp
#include "D2Assert.h"
// Iblis-Codex PATH_SetType00648CF0, x64 D2R field offsets.
struct Unit {int dwUnitType;};
struct Path {char pad0[0x40];Unit* pUnit;unsigned dwFlags;char pad4c[4];int eType,ePrevType;char pad58[0x48];int dwVelocity,nPreviousVelocity;char pada8[0x15];unsigned char bDistMax;char padbe[6];int nDirOffset;};
extern const int gaPathTypeFlags[]; // 0x0000000141728470
extern const int gaOffsetForPathType[]; // 0x0000000141728420
// 0x000000014026CD40
void sub_000000014026CD40(Path* path,int type) {
 D2_ASSERT(!(path->pUnit && path->pUnit->dwUnitType==0 && type==2));
 int flag=gaPathTypeFlags[type];
 if((flag&0x2000) && !(path->dwFlags&0x4000))path->ePrevType=path->eType;
 if((flag&0x8000) && !(path->dwFlags&0x10000))path->nPreviousVelocity=path->dwVelocity;
 path->dwFlags&=0xfff800ff;int offset=gaOffsetForPathType[type];path->dwFlags|=flag;path->nDirOffset=offset;path->eType=type;
 D2_ASSERT(path->ePrevType!=11);D2_ASSERT(path->ePrevType!=8);D2_ASSERT(type!=4 || path->bDistMax<78);
}

```
