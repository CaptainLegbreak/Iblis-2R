#include "D2Assert.h"
// Full primary ItemMode.cpp2000/1555, modern four-formal specialization always checks requirements.
struct ItemData{char gap0[0x18];unsigned flags;};
struct Unit{unsigned type,classId;char gap8[8];ItemData*data;char gap18[0x1A5];unsigned char version;};
struct Inventory{unsigned signature;};
struct Grid{char gap0[0x18];Unit**items;};
struct GridInfo;
extern GridInfo g_gridInfo; // 0x141995918
struct ItemRecord{char gap0[0x12E];short type;};
struct TypeRecord{char gap0[0xA];unsigned char loc1,loc2;short ammo,quiver;};
struct Traits{int bow,crossbow,bowQuiver,crossbowQuiver,shield,weapon,twoHanded,dualWield,throwable,ring;};
ItemRecord* ItemRow(unsigned char,unsigned); // 0x14025BCE0
TypeRecord* TypeRow(unsigned char,int); // 0x14026DAD0
int Ammo(Unit*); // 0x14026E2F0
int ItemType(Unit*); // 0x14026E6D0
int Requirements(Unit*,Unit*,int,void*,void*,void*,int); // 0x14026E900
int IsA(void*,int); // 0x140273980
int BodyItem(Unit*); // 0x140273D40
void Build(Unit*,Unit*,Traits*); // 0x14027C9A0
Inventory* GetInventory(Unit*); // 0x14027D6D0
Grid* GetGrid(Inventory*,unsigned long long,const GridInfo*); // 0x140285100
__forceinline Unit* Body(Inventory*i,unsigned location){if(!i)return nullptr;if(i->signature!=0x1020304)return nullptr;if(location>=13)return nullptr;auto g=GetGrid(i,0,&g_gridInfo);if(!g)return nullptr;return g->items[location];}
__forceinline int Equipped(Unit*u){if(u->type!=4)return 0;auto d=u->data;if(!d)return 0;if(!(d->flags&0x10))return 0;if(d->flags&0x100)return 0;if(d->flags&0x4000)return 0;return 1;}
__forceinline int IsPotion(Unit*u){auto r=ItemRow(u->version,u->classId);return r&&r->type==38;}
__forceinline void Locations(Unit*u,unsigned char*a,unsigned char*b){if(u&&u->type==4){auto r=ItemRow(u->version,u->classId);int type=-1;if(r)type=r->type;auto t=TypeRow(u->version,type);if(t){*a=t->loc1;*b=t->loc2;return;}}*a=0;*b=0;}
__forceinline int Quiver(unsigned char v,int type){auto r=TypeRow(v,type);return r?r->quiver:0;}
__forceinline int Compatible(Traits*a,Traits*b){if(a->bow&&b->bowQuiver||a->bowQuiver&&b->bow)return 1;if(a->crossbow&&b->crossbowQuiver||a->crossbowQuiver&&b->crossbow)return 1;if(a->weapon&&!a->twoHanded&&b->shield||b->weapon&&!b->twoHanded&&a->shield)return 1;if(a->weapon&&!a->twoHanded&&b->weapon&&!b->twoHanded&&a->dualWield&&b->dualWield)return 1;if(a->ring&&b->ring)return 1;return 0;}
// 0x14027CB60
int sub_000000014027CB60(Unit*u,Unit*item,int*out,int skip){D2_ASSERT(u);D2_ASSERT(item);if(!Requirements(item,u,0,nullptr,nullptr,nullptr,0)||!BodyItem(item)||!Equipped(item)||IsPotion(item))return 0;auto inventory=GetInventory(u);auto right=Body(inventory,4);auto left=Body(inventory,5);if(Quiver(item->version,ItemType(item))){if(!right||!IsA(item,Ammo(right))){if(!left||!IsA(item,Ammo(left)))return 0;}}unsigned char first,second;Locations(item,&first,&second);if(first==second){if(!Body(inventory,first)){*out=first;return 1;}return 0;}Traits a,b;Build(u,item,&a);auto i1=Body(inventory,first);auto i2=Body(inventory,second);if(i1&&i2)return 0;if(!i1&&!i2){*out=first;return 1;}if(i1){Build(u,i1,&b);if(!Compatible(&a,&b))return 0;*out=second;return 1;}Build(u,i2,&b);if(!Compatible(&a,&b))return 0;*out=first;return 1;}

