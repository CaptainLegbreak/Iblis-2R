#include "D2Assert.h"
extern "C" long _InterlockedIncrement(long volatile*);
#pragma intrinsic(_InterlockedIncrement)

struct Light{char prefix[0x1C];int capacity;};
// Primary D2ClientOverlay.h with natural x64 pointer growth and modern unique identifier.
struct Overlay{int type,id,current,nextOverlay,nextState,speed,frame,frames,x,y;unsigned delay,stamp,delayStart;int front,state,active;Light*light;char reserved[0x60];unsigned uniqueId;Overlay*next;};
static_assert(sizeof(Overlay)==0xB8,"current overlay");
struct Gfx{char prefix[0x440];Overlay*overlays;};
struct Monster{char prefix[0x1C];int durielFlag;};
struct Seed{unsigned low,high;};
struct Unit{unsigned type;int classId,id,mode;Monster*data;char gap18[0x10];Seed seed;char gap30[0x2C];int frame,previous;char gap64[6];unsigned char action;char gap6B[0xD];Gfx*gfx;char gap80[0xA4];unsigned flags;unsigned flagsEx;char gap12C[0x91];unsigned char version;};

struct MonRecord{char prefix[4];unsigned char flags;char gap5[7];unsigned char height;};
struct OverlayRecord{char prefix[0xA4];unsigned char front;char gapA5[7];int x,y,height[4],rate,initialRadius,radius,delay;char gapD4;unsigned char red,green,blue;};
struct Registry_14028B4C0;
MonRecord* Mon(unsigned char,int); // 0x14006CB50
OverlayRecord* Record(unsigned char,int); // 0x14006CE00
Unit* Player(int); // 0x140073B10
void Notify(char*,const void*); // 0x1400780C0
Light* LightAlloc(Unit*,int,unsigned,char,char,char,char); // 0x140097E80
void Remove(Unit*,int,int); // 0x1400E28D0
void RemoveAll(Unit*); // 0x1400E29A0
int Frames(Unit*,const Overlay*); // 0x140114860
void Spawn(Unit*,short); // 0x140134250
Registry_14028B4C0* Events(); // 0x14028B4C0
struct sub_0000000140BC7BB0_Object;
void* Alloc(sub_0000000140BC7BB0_Object*); // 0x140BC8000
extern sub_0000000140BC7BB0_Object g_pool; // 0x141E11EB0
struct _RTL_SRWLOCK{void*Ptr;};
extern _RTL_SRWLOCK g_lock; // 0x141E11F48
extern int g_player; // 0x141EBE5EC
extern long g_overlayId; // 0x1419D50A8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct OverlayEvent{Unit*unit;Overlay*overlay;};
__forceinline int Height(Unit*u){switch(!u?6:u->type){case 0:return 1;case 1:{auto r=Mon(u->version,!u?-1:u->classId);if(!r)return 0;return (int)r->height-1;}default:return 0;}}
__forceinline void Sync(Overlay*o,Gfx*g){for(auto p=g->overlays;p;p=p->next){if(p->type==8&&p!=o){if(p->state==o->state){o->active=p->active;o->current=p->current;return;}if(p->active){o->active=0;return;}}}o->active=1;o->current=0;}
// Full Client/GAME/Game.cpp1722 high-first64 RNG and unsigned power-test Limited packet, reached by actual Gfx ITEMS_RollLimitedRandomNumber call.
__forceinline Seed*GetSeed(Unit*u){D2_ASSERT(u);return &u->seed;}
__forceinline unsigned long long Roll(Seed*s){unsigned long long n=(unsigned long long)s->low*0x6AC690C5+s->high;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
__forceinline unsigned Limited(Unit*u,int maximum){auto seed=GetSeed(u);if(maximum<=0)return 0;if(((unsigned)maximum-1)&(unsigned)maximum)return (unsigned)Roll(seed)%maximum;return (unsigned)(Roll(seed)&(maximum-1));}
// Full CUnit.cpp601 mask-valued helper, specialized only at actual constantflag2; preserve returned integer mask boundary.
__forceinline int MonFlag(Unit*u){auto row=Mon(u->version,u->classId);if(!row)return 0;return row->flags&4;}
// Complete source AddUnitOverlay specialized by actual constant arguments, with modern local pool and visual events.
__forceinline void Add(Unit*u,int id){auto r=Record(u->version,id);if(!r)return;auto player=Player(g_player);if(u->flagsEx&0x40000)return;if(u->type==1&&MonFlag(u))return;Remove(u,0,id);AcquireSRWLockExclusive(&g_lock);auto o=(Overlay*)Alloc(&g_pool);ReleaseSRWLockExclusive(&g_lock);D2_ASSERT(o);*o=Overlay{};o->uniqueId=_InterlockedIncrement(&g_overlayId);o->type=6;o->id=id;if(o->frames<=0)o->frames=Frames(u,o);o->frame=Limited(player,o->frames);o->x=r->x;o->y=r->y;switch(Height(u)){case -1:o->y+=75;break;case 0:o->y+=r->height[0];break;case 1:o->y+=r->height[1];break;case 2:o->y+=r->height[2];break;case 3:o->y+=r->height[3];break;}
if(r->radius){o->light=LightAlloc(u,1,r->initialRadius,(char)0xFF,r->red,r->green,r->blue);if(r->radius!=r->initialRadius){int radius=r->radius;if(radius>0){D2_ASSERT(o->light);o->light->capacity=(radius<18?radius:18)<<3;}}}auto g=u->gfx;D2_ASSERT(g);o->front=r->front;o->next=g->overlays;g->overlays=o;if(o->type==8){o->state=0;Sync(o,g);}o->frame=Limited(player,2048);o->speed=r->rate<<4;o->delay=r->delay;auto signal=(char*)Events()+0x308;OverlayEvent added={u,o};Notify(signal,&added);if(o->type==8){auto changedSignal=(char*)Events()+0x348;OverlayEvent changed={u,o};Notify(changedSignal,&changed);}}

struct D2UnitStrc;
void UNITS_AdvanceAndClampAnimation(D2UnitStrc*,float); // 0x14027FB30
struct Settings_077F30{char prefix[0x18];float step;};
extern Settings_077F30*g_0000000141E11688; // 0x141E11688
__forceinline int HasOverlay(Unit*u,int id){D2_ASSERT(u);auto gfx=u->gfx;D2_ASSERT(gfx);for(auto o=gfx->overlays;o;o=o->next)if(o->id==id)return 1;return 0;}
// Complete primary Client/UNIT/Item.cpp999; current frame-end bit and actual scaled update API retained. Full Gfx3405 mode6 overlay source above, all external APIs opaque.
// 0x1400BF170
void sub_00000001400BF170(Unit*u){D2_ASSERT(u);switch(u->mode){case 5:if(u->flagsEx&0x8000000){u->mode=3;Add(u,0x46);}else UNITS_AdvanceAndClampAnimation(reinterpret_cast<D2UnitStrc*>(u),g_0000000141E11688->step);return;case 3:u->flags|=2;if(!HasOverlay(u,0x46))Add(u,0x46);return;case 0:case 1:case 2:case 4:case 6:u->flags&=~2u;return;default:D2_ASSERT(0);}}
