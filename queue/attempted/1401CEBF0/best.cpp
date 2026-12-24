// Full primary PlrSkills.cpp1365 EndState with modern local event notification.
struct Unit{char gap0[0x28];unsigned low,high;char gap30[0x18D];unsigned char version;};
struct StateRow{short id,overlay[4],cast,remove;char gapE[2];unsigned flags;char gap14[0xD];unsigned char color;char gap22[6];short offSound;};
struct OverlayRow{char prefix[0xA8];unsigned count;};
struct List{char prefix[0x1C];int flags,state;};
struct Registry_14028B4C0;
OverlayRow* Overlay(unsigned char,int); // 0x14006CE00
void Notify(char*,const void*); // 0x1400780C0
void Add(Unit*,int,int,int,int,int,int); // 0x1400E2380
void Remove(Unit*,int,int); // 0x1400E28D0
void Sound(int,Unit*,int,int,unsigned char); // 0x14010F530
StateRow* State(unsigned char,int); // 0x1401B75D0
void Color(Unit*); // 0x1401CE150
void Reset(Unit*); // 0x1401CE6F0
// Existing protected expiry API remains entirely opaque; no implementation is included or inspected.
void Expire(unsigned char,void*); // 0x140252850
void Free(unsigned char,List*); // 0x140253270
List* Find(Unit*,int); // 0x140254A60
void Animation(Unit*,const char*,int); // 0x14027FE50
Registry_14028B4C0* Events(); // 0x14028B4C0
void Toggle(Unit*,int,int); // 0x14029D1C0
unsigned Check(Unit*,int); // 0x14029D380
extern const char g_debug[]; // 0x1415F6C40
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline unsigned long long Roll(Unit*u){unsigned long long n=u->high+0x6AC690C5ull*u->low;u->low=(unsigned)n;u->high=(unsigned)(n>>32);return n;}
// Full D2MOO D2Seed.h Limited, current split seed fields retain low/high publications.
__forceinline unsigned Limited(Unit*u,int maximum){if(maximum>0){if((maximum-1)&maximum)return (unsigned)Roll(u)%maximum;return (unsigned)(Roll(u)&(maximum-1));}return 0;}
__forceinline unsigned Count(Unit*u,int id){auto r=Overlay(Version(u),id);return r?r->count:0;}
__forceinline void Variants(Unit*u,int id){if(id==-1)return;int count=Count(u,id);for(int i=0;i<count;++i)Remove(u,0,id+i);}
// 0x1401CEBF0
void sub_00000001401CEBF0(Unit*u,int state){if(!u)return;auto version=Version(u);auto row=State(version,state);if(!row)return;if(Check(u,state)){auto list=Find(u,state);if(list&&state==list->state){Expire(Version(u),list);if(list->flags>=0)Free(version,list);}if(row->offSound>=0)Sound(row->offSound,u,0,0,0);}Toggle(u,state,0);if(row->color)Color(u);if(row->remove>=0){int overlay=row->remove;if(overlay!=-1)overlay+=Limited(u,Count(u,overlay));Add(u,overlay,4,0,-1,-1,0);}if(row->overlay[0]>=0)Variants(u,row->overlay[0]);if(row->overlay[1]>=0)Variants(u,row->overlay[1]);if(state==1){auto signal=(char*)Events()+0x228;Unit*eventUnit=u;Notify(signal,&eventUnit);}if(row->flags&0x10)Reset(u);else Animation(u,g_debug,0);}


