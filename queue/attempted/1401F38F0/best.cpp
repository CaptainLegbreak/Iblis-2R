#include <intrin.h>

#include <cstring>
#pragma pack(push,4)
struct Point_1F38F0{unsigned long long packed; int X()const{return (int)packed;} int Y()const{return (int)(packed>>32);} };
#pragma pack(pop)
struct Widget_1F38F0;
struct VTable_1F38F0{void*slots0[18];Point_1F38F0*(*Transform)(Widget_1F38F0*,Point_1F38F0*,unsigned long long);void*slots98[5];void*(*Query)(Widget_1F38F0*,Point_1F38F0*);};
struct Widget_1F38F0{VTable_1F38F0*vptr;char pad8[0x53c];Point_1F38F0 cached;};
struct Manager_1F38F0{char pad0[0x178];Widget_1F38F0*captured;char pad180[0x10];Widget_1F38F0*selected;};
struct UI_1F38F0{char pad0[0xd0];Manager_1F38F0*manager;};
struct Player_1F38F0{unsigned int tag;char pad4[0x3c];void*inventory;};
struct Unit;
Unit*sub_0000000140073B10(int); // 0x0000000140073B10
Unit*sub_000000014006DD30(int,int); // 0x000000014006DD30
void*GetPlayerData(Unit*); // 0x000000014027D6D0
extern UI_1F38F0*g_0000000141EF6910; // 0x0000000141EF6910
extern unsigned char g_0000000141EDADCD; // 0x0000000141EDADCD
extern unsigned long long g_0000000141EDADD0; // 0x0000000141EDADD0
// iblis: differs observed physical packed cursor pair; legacy pointer views impose an unsupported pointer lifetime.
extern int g_0000000141EBE5EC; // 0x0000000141EBE5EC
extern int g_0000000141EDB0CC; // 0x0000000141EDB0CC
extern int g_0000000141EDB0D4; // 0x0000000141EDB0D4
// Looks up a fixed key in the global registry and returns whether its object's flag at +8 is set.
struct Flag_14021BED0
{
    void* pVtbl;                            // 0x00
    bool bEnabled;                          // 0x08
};

struct Holder_14021BED0
{
    Flag_14021BED0* pFlag;                  // 0x00
};

struct Value_14021BED0
{
    char unk0x00[0x10];
    Holder_14021BED0* pHolder;              // 0x10
};

struct Node_14021BED0
{
    Node_14021BED0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_14021BED0* pValue;                // 0x10
};

struct Registry_14021BED0
{
    unsigned long long nBuckets;            // 0x00
    Node_14021BED0** ppBuckets;             // 0x08
};

extern void* g_0000000141EF6918;   // 0x0000000141EF6918

inline Node_14021BED0** FindLink_14021BED0(Registry_14021BED0* pRegistry, unsigned long long nHash, unsigned long long nKey)
{
    Node_14021BED0** ppLink = &pRegistry->ppBuckets[(pRegistry->nBuckets - 1) & nHash];
    for (Node_14021BED0* pNode = *ppLink; pNode && pNode->nKey != nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    return ppLink;
}

// 0x000000014021BED0
static __declspec(noinline) bool sub_000000014021BED0()
{
    Registry_14021BED0* pRegistry = static_cast<Registry_14021BED0*>(g_0000000141EF6918);
    if (!pRegistry->ppBuckets)
        return false;
    Node_14021BED0* pNode = *FindLink_14021BED0(pRegistry, 0xF171426DC91F2D97ULL, 0x825996A80BE4B12EULL);
    if (!pNode)
        return false;
    Flag_14021BED0* pFlag = pNode->pValue->pHolder->pFlag;
    return pFlag && pFlag->bEnabled;
}

inline void*Inventory_1F38F0(Player_1F38F0*data){void*inventory=nullptr;if(data){if(data->tag==0x1020304)inventory=data->inventory;}return inventory;}
// Non-original explicit physical virtual ABI: Transform returns a Point pointer; consume the actual returned pointer rather than assuming the out buffer is fully written. Actual private registry body exposes real caller clobbers.
// 0x00000001401F38F0
void*sub_00000001401F38F0(Widget_1F38F0*self,Point_1F38F0*out){
 auto ui=g_0000000141EF6910;
 void*result=nullptr;Point_1F38F0 local;
 // non-original: qualified initial packed Point publication retains the native -1 home before callback selection.
 *static_cast<volatile unsigned long long*>(&local.packed)=~0ULL;Point_1F38F0 fallback;*static_cast<volatile unsigned long long*>(&fallback.packed)=~0ULL;Point_1F38F0 selected;
 
 
 auto manager=ui->manager;
 bool useMouse=manager->captured==self&&!sub_000000014021BED0();
 if(!g_0000000141EDADCD&&useMouse){Point_1F38F0 temp;local=*self->vptr->Transform(self,&temp,g_0000000141EDADD0);}
 else if(manager->selected==self)local=self->cached;
 else goto fail;
 if(local.X()==-1||local.Y()==-1)goto fail;
 void*inventory;
 if(auto unit=sub_0000000140073B10(g_0000000141EBE5EC))inventory=Inventory_1F38F0((Player_1F38F0*)GetPlayerData(unit));
 else inventory=nullptr;
 auto querySlot=&self->vptr->Query;
 // non-original: preserve call-target memory read after inventory selection.
 _ReadWriteBarrier();
 if(inventory){_ReadWriteBarrier();auto item=(*querySlot)(self,&local);if(g_0000000141EDB0CC==2&&sub_000000014006DD30(g_0000000141EDB0D4,4))result=item;selected=local;goto finish;}
 _ReadWriteBarrier();result=(*querySlot)(self,&local);selected=result?local:fallback;goto finish;
 fail:selected=fallback; finish:if(out)*out=selected;return result;
}







