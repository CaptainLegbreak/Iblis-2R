// Non-original partial AdvancedStash item and inventory prefix models.
struct ItemData{char pad[0x55];unsigned char page;};
struct Unit{unsigned type,index;char p[8];ItemData* item;char pad[0x1a5];unsigned char version;};
struct Inventory{unsigned signature;char pad[0xc];Unit* first;};
struct Record_140214DE0{char data[0x1c0];};struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970*); // 0x0000000140236970
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
void sub_0000000140B57020(const char*,int,const char*,int,const char*,...); // 0x0000000140B57020
void sub_000000014023ED00(Inventory*,Unit*); // 0x000000014023ED00
void sub_0000000140238380(Unit*,int); // 0x0000000140238380
struct D2UnitStrc;
void sub_0000000140237520(D2UnitStrc*,int); // 0x0000000140237520
void sub_0000000140237590(D2UnitStrc*,int); // 0x0000000140237590
inline Unit* Next(Unit* item){if(item->type!=4)return nullptr;if(!item->item)return nullptr;auto link=(char*)item->item+0xa0;if(!link)return nullptr;return *(Unit**)(link+0x10);}
// 0x00000001402D8E20
bool sub_00000001402D8E20(Unit* owner,Unit* item){
 int index;unsigned char version;if(item){index=item->index;version=item->version;}else{index=-1;version=0;}
 if(!sub_0000000140214DE0(version,index)->data[0x1bd]){sub_0000000140B57020("AdvancedStash",4,"<>",0,"Failed AdvancedStashItemAllowed() itemClass=%d item=%p",index,item);return false;}
 auto inventory=(Inventory*)sub_0000000140236970((Unit_140236970*)owner);
 if(inventory&&inventory->signature==0x1020304){for(auto entry=inventory->first;entry;entry=Next(entry)){if(entry->index==index)return false;}}
 inventory=(Inventory*)sub_0000000140236970((Unit_140236970*)owner);sub_000000014023ED00(inventory,item);sub_0000000140238380(item,0);sub_0000000140237520((D2UnitStrc*)item,0);sub_0000000140237590((D2UnitStrc*)item,0);
 if(item&&item->type==4&&item->item)item->item->page=4;
 return true;
}
