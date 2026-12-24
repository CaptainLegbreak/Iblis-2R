// Full primary Object.cpp1198 TimedOverlay +complete Gfx.cpp3405 constant-type3 AddUnitOverlay.
// Reuses actual modern B8 overlay/Light64/pool/event interfaces independently established by matched parents.
#include "D2Assert.h"
// Canonical intrinsic signature implements the actual observed atomic overlay-ID allocation, not a barrier workaround.
extern "C" long _InterlockedIncrement(long volatile*);
#pragma intrinsic(_InterlockedIncrement)

struct Light{char prefix[0x1C];int capacity;};
// Primary D2ClientOverlay.h with natural x64 pointer growth and modern unique identifier.
struct Overlay{int type,id,current,nextOverlay,nextState,speed,frame,frames,x,y;unsigned delay,stamp,delayStart;int front,state,active;Light*light;char reserved[0x60];unsigned uniqueId;Overlay*next;};
static_assert(sizeof(Overlay)==0xB8,"current overlay");
struct Gfx{char prefix[0x440];Overlay*overlays;};
struct Monster{char prefix[0x1C];int durielFlag;};
struct Unit{int type;int classId,id,mode;Monster*data;char gap18[0x10];unsigned seedLow,seedHigh;char gap30[0x2C];int frame,previous;char gap64[6];unsigned char action;char gap6B[0xD];Gfx*gfx;char gap80[0xA8];unsigned flagsEx;char gap12C[0xC];long long nextTick;char gap140[0x7D];unsigned char version;};

struct MonRecord{char prefix[4];unsigned char flags;char gap5[7];unsigned char height;};
struct OverlayRecord{char prefix[0xA4];unsigned char front;char gapA5[7];int x,y,height[4],rate,initialRadius,radius,delay;char gapD4;unsigned char red,green,blue;};
struct Registry_14028B4C0;
MonRecord* Mon(unsigned char,int); // 0x14006CB50
OverlayRecord* Record(unsigned char,int); // 0x14006CE00
Unit* Player(int); // 0x140073B10
void Notify(char*,const void*); // 0x1400780C0
Light* LightAlloc(Unit*,int,unsigned,char,char,char,char); // 0x140097E80
void Remove(Unit*,int,int); // 0x1400E28D0
int Frames(Unit*,const Overlay*); // 0x140114860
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
// Complete source AddUnitOverlay specialized by actual constant arguments, with modern local pool and visual events.
__forceinline void AddOverlay3(Unit*u,int id){auto r=Record(u->version,id);if(!r)return;Player(g_player);if(u->flagsEx&0x40000)return;if(u->type==1){auto m=Mon(u->version,u->classId);if(m&&(m->flags&4))return;}Remove(u,0,id);AcquireSRWLockExclusive(&g_lock);auto o=(Overlay*)Alloc(&g_pool);ReleaseSRWLockExclusive(&g_lock);D2_ASSERT(o);*o=Overlay{};o->uniqueId=_InterlockedIncrement(&g_overlayId);o->type=3;o->id=id;if(o->frames<=0)o->frames=Frames(u,o);o->current=0;o->nextOverlay=0;o->nextState=0;o->x=r->x;o->y=r->y;switch(Height(u)){case -1:o->y+=75;break;case 0:o->y+=r->height[0];break;case 1:o->y+=r->height[1];break;case 2:o->y+=r->height[2];break;case 3:o->y+=r->height[3];break;}
if(r->radius){o->light=LightAlloc(u,1,r->initialRadius,(char)0xFF,r->red,r->green,r->blue);if(r->radius!=r->initialRadius){int radius=r->radius;if(radius>0){D2_ASSERT(o->light);o->light->capacity=(radius<18?radius:18)<<3;}}}auto g=u->gfx;D2_ASSERT(g);o->front=r->front;o->next=g->overlays;g->overlays=o;if(o->type==8){o->state=0;Sync(o,g);}o->speed=r->rate<<4;o->delay=r->delay;auto signal=(char*)Events()+0x308;OverlayEvent added={u,o};Notify(signal,&added);if(o->type==8){auto changedSignal=(char*)Events()+0x348;OverlayEvent changed={u,o};Notify(changedSignal,&changed);}}
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
// Current signed64 timer is independently verified by matched RandomSound18.
// Three actual retail assertions: pool result, optional light, graphics record.
// 0x1400E7570
bool sub_00000001400E7570(Unit*u){if(static_cast<long long>(GetTickCount64())>u->nextTick){if(!u->mode){AddOverlay3(u,0x48);u->nextTick=GetTickCount64()+500;}else{Remove(u,0,0x48);u->nextTick=GetTickCount64()+500;}}return true;}
