// Non-original partial AdvancedStash item and inventory prefix models.
struct ItemData{char pad[0x55];unsigned char page;};
struct Unit{unsigned type,index;char p[8];ItemData* item;char pad[0x1a5];unsigned char version;};
struct Inventory{unsigned signature;char pad[0xc];Unit* first;};
struct Record_14025BCE0{char data[0x1c0];};struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0*); // 0x000000014027D6D0
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
void sub_0000000140BD1C10(const char*,int,const char*,int,const char*,...); // 0x0000000140BD1C10
void sub_0000000140285CC0(Inventory*,Unit*); // 0x0000000140285CC0
void sub_000000014027F320(Unit*,int); // 0x000000014027F320
struct D2UnitStrc;
void sub_000000014027E470(D2UnitStrc*,int); // 0x000000014027E470
void sub_000000014027E4E0(D2UnitStrc*,int); // 0x000000014027E4E0
inline Unit* Next(Unit* item){if(item->type!=4)return nullptr;if(!item->item)return nullptr;auto link=(char*)item->item+0xa0;if(!link)return nullptr;return *(Unit**)(link+0x10);}
// 0x00000001403222F0
bool sub_00000001403222F0(Unit* owner,Unit* item){
 int index;unsigned char version;if(item){index=item->index;version=item->version;}else{index=-1;version=0;}
 if(!sub_000000014025BCE0(version,index)->data[0x1bd]){sub_0000000140BD1C10("AdvancedStash",4,"<>",0,"Failed AdvancedStashItemAllowed() itemClass=%d item=%p",index,item);return false;}
 auto inventory=(Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)owner);
 if(inventory&&inventory->signature==0x1020304){for(auto entry=inventory->first;entry;entry=Next(entry)){if(entry->index==index)return false;}}
 inventory=(Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)owner);sub_0000000140285CC0(inventory,item);sub_000000014027F320(item,0);sub_000000014027E470((D2UnitStrc*)item,0);sub_000000014027E4E0((D2UnitStrc*)item,0);
 if(item&&item->type==4&&item->item)item->item->page=4;
 return true;
}
