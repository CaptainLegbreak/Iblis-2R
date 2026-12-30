// Full primary PlrSkills.cpp1365 EndState with modern local event notification.
struct Unit{char gap0[0x28];unsigned low,high;char gap30[0x18D];unsigned char version;};
struct Record_140180910{short id,overlay[4],cast,remove;char gapE[2];unsigned flags;char gap14[0xD];unsigned char color;char gap22[6];short offSound;};
struct Record_140067400{char prefix[0xA8];unsigned count;};
struct Entry_14020EC20{char prefix[0x1C];int flags,state;};
struct Registry_140244490;
Record_140067400* Overlay(unsigned char,int); // 0x140067400
void Notify(char*,const void*); // 0x14006E4A0
void GFX_AddUnitOverlay(Unit*,int,int,int,int,int,int); // 0x1400CAD10
// iblis: differs this unit declares it on its own view of the same types
void Remove(Unit*,int,int); // 0x1400CB260
void SOUNDINST_PlaySound(int,Unit*,int,int,unsigned char); // 0x1400F0180
// iblis: differs this unit declares it on its own view of the same types
Record_140180910* State(unsigned char,int); // 0x140180910
void Color(Unit*); // 0x14018BCA0
void Reset(Unit*); // 0x14018C240
// Existing protected expiry API remains entirely opaque; no implementation is included or inspected.
void Expire(unsigned char,void*); // 0x14020D2B0
void STATLIST_FreeStatList(unsigned char,Entry_14020EC20*); // 0x14020D610
// iblis: differs this unit declares it on its own view of the same types
Entry_14020EC20* Find(Unit*,int); // 0x14020EC20
// iblis: differs this unit declares it on its own view of the same types
void UnitUpdateAnimRateAndVel(Unit*,const char*,int); // 0x140238EB0
Registry_140244490* Events(); // 0x140244490
void Toggle(Unit*,int,int); // 0x1402554A0
unsigned Check(Unit*,int); // 0x140255660
extern const char g_debug[]; // 0x141568C30
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline unsigned long long Roll(Unit*u){unsigned long long n=u->high+0x6AC690C5ull*u->low;u->low=(unsigned)n;u->high=(unsigned)(n>>32);return n;}
// Full D2MOO D2Seed.h Limited, current split seed fields retain low/high publications.
__forceinline unsigned long long Limited(Unit*u,int maximum){if(maximum>0){if((maximum-1)&maximum)return (unsigned)Roll(u)%maximum;return (unsigned)(Roll(u)&(maximum-1));}return 0;}
__forceinline unsigned Count(Unit*u,int id){auto r=Overlay(Version(u),id);return r?r->count:0;}
__forceinline void Variants(Unit*u,int id){if(id==-1)return;int count=Count(u,id);for(int i=0;i<count;++i)Remove(u,0,id+i);}
// 0x14018C720
void sub_000000014018C720(Unit*u,int state){if(!u)return;auto version=Version(u);auto row=State(version,state);if(!row)return;if(Check(u,state)){auto list=Find(u,state);if(list&&state==list->state){Expire(Version(u),list);if(list->flags>=0)STATLIST_FreeStatList(version,list);}if(row->offSound>=0)SOUNDINST_PlaySound(row->offSound,u,0,0,0);}Toggle(u,state,0);if(row->color)Color(u);if(row->remove>=0){int overlay=row->remove;if(overlay!=-1)overlay+=Limited(u,Count(u,overlay));GFX_AddUnitOverlay(u,overlay,4,0,-1,-1,0);}if(row->overlay[0]>=0)Variants(u,row->overlay[0]);if(row->overlay[1]>=0)Variants(u,row->overlay[1]);if(state==1){auto signal=(char*)Events()+0x228;Unit*eventUnit=u;Notify(signal,&eventUnit);}if(row->flags&0x10)Reset(u);else UnitUpdateAnimRateAndVel(u,g_debug,0);}


