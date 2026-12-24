struct ItemData {char pad00[0x18];unsigned flags;char pad1C[0x39];unsigned char page;};
struct Unit {int type;char pad04[0xc];ItemData* item;};
inline ItemData* GetItemData(Unit* item){return item&&item->type==4&&item->item?item->item:nullptr;}
inline ItemData* GetItemDataByType(Unit* item){if(item&&item->type==4)return item->item;return nullptr;}
inline int ItemFlag(Unit* item, unsigned int mask)
{
    if (item->type == 4 && item->item)
        return item->item->flags & mask;
    return 0;
}

inline int CanEquip(Unit* item){if(item)return !ItemFlag(item,0x100)&&!ItemFlag(item,0x4000);return false;}
int IsA(void*,int); // 0x0000000140273980
int sub_000000014026E900(Unit*,Unit*,int,int*,int*,int*,int); // 0x000000014026E900
// iblis: differs the same object under the type this unit uses
// ITEMS_IsCharmUsable, Codex0062FF70, preserving real itemflag helpers.
// 0x0000000140275A00
int sub_0000000140275A00(Unit* item,Unit* player){if(!CanEquip(item))return 0;if(!IsA(item,13))return 0;auto data=GetItemData(item);if(!data)return 0;if(data->page!=0)return 0;if(sub_000000014026E900(item,player,0,nullptr,nullptr,nullptr,0))return 1;return 0;}
