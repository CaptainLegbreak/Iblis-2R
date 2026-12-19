#include "D2Assert.h"
struct Unit;struct Sequence;
struct Seed{unsigned low,high;};struct MonsterData{char p[0x2C];int last;};
struct AnimData{char p[8];int frames;};
struct Unit{int type,cls,id,mode;MonsterData* data;char p18[0x10];Seed seed;char p30[0x10];Sequence* sequence;char p48[4];int seqFrame,prevSeq;char p54[8];int frame,prevFrame,count;short speed;unsigned char action;char p6B[5];AnimData* anim;char p78[0xB0];unsigned flags;char p12C[0x91];unsigned char version;};
struct ObjectRecord{char p[0x98];int frames[8];short delta[8];char pC8[0x21];unsigned char start[8];char pF1[0x42];unsigned char sync;};
struct MissileRecord{char p[0xC6];short rate;char pC8[0xD8];unsigned char length;};
int UNITS_GetFrameBonus(Unit*); // 0x0000000140282A30
// iblis: differs equivalent source-local partial unit pointer view, int-return ABI.
void sub_0000000140293F90(Unit*,int*,int*,int*); // 0x0000000140293F90
// iblis: differs equivalent physical int/unsigned mode/class word pointer views, source matches ConvertMode.
void sub_000000014027EEF0(Unit*,int); // 0x000000014027EEF0
void sub_000000014027F740(Unit*); // 0x000000014027F740
// iblis: differs equivalent partial unit pointer view; actual sequence initialization helper.
void sub_000000014027FE50(Unit*,const void*,int); // 0x000000014027FE50
ObjectRecord* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
// iblis: differs equivalent object-table record pointer view.
MissileRecord* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
// iblis: differs equivalent missile-table record pointer view.
extern char g_00000001415F6C40[]; // 0x00000001415F6C40
// Complete primary SEED.h limited RNG; low32 modulo, full64 state update, no extra random draws.
inline unsigned long long Roll(Seed* s){auto value=(unsigned long long)s->low*0x6AC690C5+s->high;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return value;}
inline unsigned Limited(Seed* s,int max){if(max>0){if((max-1)&max)return(unsigned)Roll(s)%(unsigned)max;return(unsigned)Roll(s)&(max-1);}return 0;}
// Full Codex Units.cpp3834 +D2MOO Units.cpp751 ordinary animation roles; modern common tail snapshots previous frames and resets monster last-frame.
// 0x000000014027F030
int sub_000000014027F030(Unit* u){
 D2_ASSERT(u);u->action=0;u->frame=UNITS_GetFrameBonus(u)<<8;
 int type=u->type;int mode=u->mode;int cls=u->cls;sub_0000000140293F90(u,&type,&cls,&mode);
 switch(type){
 case 0:
 if(mode==3||mode==19)sub_000000014027EEF0(u,cls);
 if(mode==18){sub_000000014027F740(u);sub_000000014027FE50(u,g_00000001415F6C40,0);}
 else{u->sequence=nullptr;sub_000000014027FE50(u,g_00000001415F6C40,0);u->count=u->anim->frames<<8;}break;
 case 1:
 if(u->type==0&&(u->flags&8)){if(mode==13||mode==15)sub_000000014027EEF0(u,u->cls);}
 if(mode==14){sub_000000014027F740(u);sub_000000014027FE50(u,g_00000001415F6C40,0);}
 else{sub_000000014027FE50(u,g_00000001415F6C40,0);u->sequence=nullptr;u->count=u->anim->frames<<8;}break;
 case 2:{D2_ASSERT(mode<8);auto record=sub_000000014029C050(u->version,u->cls);u->count=record->frames[mode];int start=record->start[mode]<<8;short speed=record->delta[mode];u->frame=start;
 if(record->sync)u->speed=speed;
 else{int value=Limited(&u->seed,speed>>3)+speed-(short)(speed>>4);value=value<=0?0:value;if(value>=0x7FFF)value=0x7FFF;u->speed=(short)value;}break;}
 case 4:switch(mode){case 5:u->speed=0x100;u->count=0x1100;break;case 3:u->speed=0;u->count=0x1100;u->frame=0x1000;break;}break;
 case 3:{auto record=sub_00000001400DD730(u->version,u->cls);if(!record)return 0;u->speed=(short)(((int)record->rate<<8)/1024);u->count=record->length<<8;break;}
 }
 u->prevFrame=u->frame;u->flags&=~0x8000000u;u->prevSeq=u->seqFrame;if(u->type==1)u->data->last=-1;return 1;
}
