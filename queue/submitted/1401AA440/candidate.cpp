// Full MonUnique970 StateBurstNeutral, independently validated UMOD20/2 andexact17 siblings.
// Modern frame-crossing predicate already independently exact1AA330/1AA3D0, allthree callbackinputs retained.
#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0;
struct Unit{char p0[12];int mode;char p10[0x4C];int frame,previous;char p64[0x24];StatList*stats;char p90[301];unsigned char version;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x140250F10
void sub_00000001401AA0D0(Unit*,int,int); // 0x1401AA0D0
inline int Level(Unit*u){auto stats=u->stats;if(!stats)return 0;auto r=sub_00000001400F94C0(u->version,12);if(!r)return 0;return GetTotal(stats,12<<16,reinterpret_cast<StatRecord*>(r));}
// 0x1401AA440
void sub_00000001401AA440(Unit*u,int state,int set){D2_ASSERT(u);if(u->mode!=3&&u->mode)return;if((u->previous&~0xFF)>=0x200)return;if((u->frame&~0xFF)<0x200)return;sub_00000001401AA0D0(u,225,Level(u));}

