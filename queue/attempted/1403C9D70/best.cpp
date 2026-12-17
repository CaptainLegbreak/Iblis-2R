// iblis: std:c++17
#include <string.h>
struct Meta_1403C9FF0 { unsigned long long nTagged; };

static __declspec(noinline) bool sub_00000001403C9FF0(const Meta_1403C9FF0*);
// 0x00000001403C9FF0
static bool sub_00000001403C9FF0(const Meta_1403C9FF0* pMeta)
{
    const void* pResult = pMeta;
    // non-original: byte view of the tag bit; the original tests the low byte, then reloads the qword
    if (*reinterpret_cast<const unsigned char*>(pMeta) & 1)
        pResult = (const void*)(pMeta->nTagged & ~1ull);
    return pResult != nullptr;
}

struct Game_1403C9D70;struct Unit_1403C9D70;struct Object_1403C9D70;
struct Identity_1403C9D70 {int type,id;Identity_1403C9D70():type(6),id(-1){} };
typedef int(*Fn_1403C9D70)(Game_1403C9D70*,int,Unit_1403C9D70*,Object_1403C9D70*,void*,int,int,int,Identity_1403C9D70*);
struct Event_1403C9D70 {unsigned char type;char pad1;unsigned short flags;int count;char pad8[4];int arg1,arg2,arg3;Identity_1403C9D70 identity;Fn_1403C9D70 callback;Event_1403C9D70* prev;Event_1403C9D70* next;};
struct Unit_1403C9D70 {char p0[0xe0];Event_1403C9D70* events;};
struct Target_1403C9D70 {virtual void S0();virtual int Invoke(Game_1403C9D70*&,int&,Unit_1403C9D70*&,Object_1403C9D70*&,void*&,int&,int&,int&,Identity_1403C9D70&,Fn_1403C9D70&);};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
extern char g_0000000141D0B100; // 0x0000000141D0B100
struct Free_1403C9D70 {virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
// 0x00000001403C9D70
int sub_00000001403C9D70(Game_1403C9D70* game,int type,Unit_1403C9D70* unit,Object_1403C9D70* object,void* extra,const Meta_1403C9FF0* meta){
 if(!unit)return 0;int result=0;for(auto e=unit->events;e;){auto next=e->next;if(e->type==type){bool active=(unsigned char)e->flags&1;e->flags|=1;Identity_1403C9D70 identity;identity=e->identity;auto callback=e->callback;int a=e->arg3,b=e->arg2,c=e->arg1;
 if(sub_00000001403C9FF0(meta)){auto gameCopy=game;int typeCopy=type;auto unitCopy=unit;auto objectCopy=object;auto extraCopy=extra;auto callbackCopy=callback;int cCopy=c,bCopy=b,aCopy=a;auto target=(Target_1403C9D70*)meta;if(*(const unsigned char*)meta&1)target=(Target_1403C9D70*)(meta->nTagged&~1ull);result=target->Invoke(gameCopy,typeCopy,unitCopy,objectCopy,extraCopy,cCopy,bCopy,aCopy,identity,callbackCopy);}
 else result=callback(game,type,unit,object,extra,c,b,a,&identity);
 next=e->next;if(!active){e->flags&=0xfffe;if((e->flags&2)||e->count==0){if(e->prev)e->prev->next=next;else unit->events=next;if(e->next)e->next->prev=e->prev;sub_00000001407D0100();reinterpret_cast<Free_1403C9D70*>(&g_0000000141D0B100)->Free(e);}}}
 e=next;}return result;
}
