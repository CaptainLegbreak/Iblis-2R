// iblis: std:c++17
#include <string.h>
struct Meta_14037E340 { unsigned long long nTagged; };

static __declspec(noinline) bool sub_000000014037E340(const Meta_14037E340*);
// 0x000000014037E340
static bool sub_000000014037E340(const Meta_14037E340* pMeta)
{
    const void* pResult = pMeta;
    // non-original: byte view of the tag bit; the original tests the low byte, then reloads the qword
    if (*reinterpret_cast<const unsigned char*>(pMeta) & 1)
        pResult = (const void*)(pMeta->nTagged & ~1ull);
    return pResult != nullptr;
}

struct Game_14037E0C0;struct Unit_14037E0C0;struct Object_14037E0C0;
struct Identity_14037E0C0 {int type,id;Identity_14037E0C0():type(6),id(-1){} };
typedef int(*Fn_14037E0C0)(Game_14037E0C0*,int,Unit_14037E0C0*,Object_14037E0C0*,void*,int,int,int,Identity_14037E0C0*);
struct Event_14037E0C0 {unsigned char type;char pad1;unsigned short flags;int count;char pad8[4];int arg1,arg2,arg3;Identity_14037E0C0 identity;Fn_14037E0C0 callback;Event_14037E0C0* prev;Event_14037E0C0* next;};
struct Unit_14037E0C0 {char p0[0xe0];Event_14037E0C0* events;};
struct Target_14037E0C0 {virtual void S0();virtual int Invoke(Game_14037E0C0*&,int&,Unit_14037E0C0*&,Object_14037E0C0*&,void*&,int&,int&,int&,Identity_14037E0C0&,Fn_14037E0C0&);};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
extern char g_0000000141C1BEE0; // 0x0000000141C1BEE0
struct Free_14037E0C0 {virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
// 0x000000014037E0C0
int sub_000000014037E0C0(Game_14037E0C0* game,int type,Unit_14037E0C0* unit,Object_14037E0C0* object,void* extra,const Meta_14037E340* meta){
 if(!unit)return 0;int result=0;for(auto e=unit->events;e;){auto next=e->next;if(e->type==type){bool active=(unsigned char)e->flags&1;e->flags|=1;Identity_14037E0C0 identity;identity=e->identity;auto callback=e->callback;int a=e->arg3,b=e->arg2,c=e->arg1;
 if(sub_000000014037E340(meta)){auto gameCopy=game;int typeCopy=type;auto unitCopy=unit;auto objectCopy=object;auto extraCopy=extra;auto callbackCopy=callback;int cCopy=c,bCopy=b,aCopy=a;auto target=(Target_14037E0C0*)meta;if(*(const unsigned char*)meta&1)target=(Target_14037E0C0*)(meta->nTagged&~1ull);result=target->Invoke(gameCopy,typeCopy,unitCopy,objectCopy,extraCopy,cCopy,bCopy,aCopy,identity,callbackCopy);}
 else result=callback(game,type,unit,object,extra,c,b,a,&identity);
 next=e->next;if(!active){e->flags&=0xfffe;if((e->flags&2)||e->count==0){if(e->prev)e->prev->next=next;else unit->events=next;if(e->next)e->next->prev=e->prev;sub_000000014075F1C0();reinterpret_cast<Free_14037E0C0*>(&g_0000000141C1BEE0)->Free(e);}}}
 e=next;}return result;
}
