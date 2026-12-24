struct ItemData{char pad[0x18];unsigned flags;};
struct Unit{int nType,nClass,nId,nMode;ItemData*data;};
struct Inventory{unsigned signature;char pad04[0x34];int nItemId;};
struct Grid{char pad00[0x18];Unit**slots;};struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
Grid* INVENTORY_GetGrid(Inventory*,int,GridInfo*); // 0x0000000140285100
// iblis: differs the same object under the type this unit uses
int IsA(void*,int); // 0x0000000140273980
Unit* sub_0000000140286B70(Inventory*); // 0x0000000140286B70
// Complete source Inventory.cpp2706 body-location helper, inlined across LTCG.
inline Unit* Body(Inventory*p,int slot){Unit*item;if(!p||p->signature!=0x1020304)item=nullptr;else{Grid*g=INVENTORY_GetGrid(p,0,&g_GridInfo);if(!g)item=nullptr;else item=g->slots[slot];}return item;}
// Actual null-safe item data/type and flag accessor chain, Items.cpp913/2929.
inline ItemData* Data(Unit*u){if(!u||u->nType!=4)return nullptr;return u->data;}
inline int Flag(Unit* u, unsigned int mask)
{
    if (u->nType == 4 && u->data)
        return u->data->flags & mask;
    return 0;
}

inline int CanEquip(Unit*u){if(u)return !Flag(u,0x100)&&!Flag(u,0x4000);return 0;}
// Complete primary Inventory.cpp2424, all direct dependencies positively identified ordinary inventory/item gameplay.
// 0x00000001402884A0
int INVENTORY_GetEquippedWeapon(Inventory*p,Unit**out,int*body,int*left){if(!p)return 0;*left=0;Unit*l=sub_0000000140286B70(p);Unit*item=Body(p,4);if(CanEquip(item)&&IsA(item,45)){*body=4;*out=item;if(item==l)*left=1;return 1;}item=Body(p,5);if(CanEquip(item)&&IsA(item,45)){*body=5;*out=item;if(item==l)*left=1;return 1;}*out=nullptr;return 0;}
