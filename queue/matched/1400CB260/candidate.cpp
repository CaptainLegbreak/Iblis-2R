#include "D2Assert.h"
struct Overlay{int type,id,current,nextId;char gap10[0xA0];Overlay*next;};
struct Gfx{char prefix[0x440];Overlay*overlays;};
struct Unit{char prefix[0x78];Gfx*gfx;char gap80[0x13D];unsigned char version;};
struct Record_140067400;
Record_140067400*sub_0000000140067400(unsigned char,int); // 0x140067400
void sub_00000001400C6EF0(Unit*,Overlay*); // 0x1400C6EF0
// iblis: differs same source-proven Unit/Overlay identities and physical two-pointer ABI; private prefix names match actual offsets. Full primary Gfx1856 RemoveStateOverlay stays opaque.
// Complete primary Gfx.cpp2610 AUTOMAP_RemoveUnitOverlay, independent ordinary caller0E2380 fullflow confirms all three source inputs; middle unused retained.
// 0x1400CB260
void sub_00000001400CB260(Unit*u,int unused,int id){if(!u)return;auto gfx=u->gfx;if(!gfx)return;D2_ASSERT(sub_0000000140067400(u->version,id));auto overlay=gfx->overlays;while(overlay){auto next=overlay->next;if(overlay->id==id){sub_00000001400C6EF0(u,overlay);return;}int type=overlay->type;if((type==4||type==9)&&(overlay->current==id||overlay->nextId==id)){sub_00000001400C6EF0(u,overlay);return;}overlay=next;}}
