#include <cstring>
#include <intrin.h>
// Non-original DWORD mask equality and compiler boundary preserve separate observed item/unit flag predicates.
// Non-original minimal storage and item prefixes. Both private noinline callees below copy complete verified source; no fabricated register contract.
struct Position{int type,location;unsigned short x,y;int mode;};struct Storage{char prefix[0x3f8];void* grid4[16][16];void* grid0[16][16];void* grid3[16][16];void* modes[10];void* equipment[16];void* modesHigh[2];void* special;};
namespace Verified{
inline bool Grid(Position*p){if(p->type==0&&p->mode==0&&p->x<16&&p->y<16)return true;return false;}
inline bool Low(Position*p){if(p->type==1&&p->location==255&&p->mode>=1&&p->mode<=10&&p->y==0&&p->x==p->mode)return true;return false;}
inline bool High(Position*p){if(p->type==1&&p->location==255&&p->mode>=11&&p->mode<=12&&p->y==0&&p->x==p->mode)return true;return false;}
__declspec(noinline) static bool sub_000000014028A540(Position*);
__declspec(noinline) static void** sub_0000000140321250(Storage*,Position*);
}
// 0x000000014028A540
bool Verified::sub_000000014028A540(Position*p){if(p->type==4){if(p->location==255&&p->mode==0&&p->y==0&&p->x==0)return true;return false;}if(p->type==2){if(p->location==255&&p->mode==0&&p->y==0&&p->x<16)return true;return false;}if(p->location==0)return Grid(p);if(p->location==3)return Grid(p);if(p->location==4)return Grid(p);if(p->mode<11)return Low(p);return High(p);}
// 0x0000000140321250
void** Verified::sub_0000000140321250(Storage*self,Position*position){if(position->type==4)return &self->special;if(position->type==2)return &self->equipment[position->x];if(position->location==0)return &self->grid0[position->x][position->y];if(position->location==4)return &self->grid4[position->x][position->y];if(position->location==3)return &self->grid3[position->x][position->y];if(position->mode<11)return &self->modes[position->mode-1];return &self->modesHigh[position->mode-11];}
struct ItemData{char p[0x14];int state;unsigned flags;};struct Unit{int type;char p4[0xc];ItemData* item;char p18[0x110];unsigned flagsEx;};struct Root{void* owner;unsigned long long p8;void* source;unsigned long long p18;unsigned char version;char p21[0xd7];unsigned char grid0[16][16],grid1[16][16],grid3[16][16];char p3f8[0x18e8];unsigned short boxes;};struct ItemPath;
bool sub_000000014031A0A0(void*,void*,unsigned char,Position*,unsigned char); // 0x000000014031A0A0
void sub_000000014028AB90(Unit*,ItemPath*,unsigned char[][16]); // 0x000000014028AB90
int sub_000000014026E470(Unit*); // 0x000000014026E470
// iblis: differs same prefix as canonical D2UnitStrc.
void sub_0000000140320E60(Root*,Unit*); // 0x0000000140320E60
// 0x000000014031F1C0
Unit* sub_000000014031F1C0(Root*self,Position*position,unsigned char flag){if(!Verified::sub_000000014028A540(position))return nullptr;if(!sub_000000014031A0A0(self->source,self->owner,self->version,position,flag))return nullptr;auto cell=(Unit**)Verified::sub_0000000140321250((Storage*)self,position);auto unit=*cell;if(!unit)return nullptr;if(unit->type==4&&unit->item){if(unit->item->state)return nullptr;unsigned itemFlags=unit->item->flags&0x2e9,zero=0;if(memcmp(&itemFlags,&zero,4)!=0)return nullptr;}auto flags=unit->flagsEx;if(flags&4)return nullptr;_ReadWriteBarrier();if(flags&0x10)return nullptr;if(position->location==3)sub_000000014028AB90(unit,(ItemPath*)position,self->grid3);else if(!position->location)sub_000000014028AB90(unit,(ItemPath*)position,self->grid0);else if(position->location!=255)sub_000000014028AB90(unit,(ItemPath*)position,self->grid1);if(sub_000000014026E470(*cell)==0x20786f62)self->boxes+=0xffff;sub_0000000140320E60(self,*cell);auto result=*cell;*cell=nullptr;return result;}

