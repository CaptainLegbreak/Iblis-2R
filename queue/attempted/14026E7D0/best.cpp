#include <cstring>
struct StatList;struct StatRecord;struct Unit;struct Link{char p[0x10];Unit* next;};struct ItemData{char p[0xA0];Link link;};
struct Unit{int type;unsigned classId;int id,mode;ItemData* item;char p18[0x70];StatList* stats;char p90[0x12D];unsigned char version;};
struct Record_14025BCE0{unsigned char data[0x1C0];};struct Record_1400F94C0{char data[0x144];};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
struct Unit_14027D6D0;void* sub_000000014027D6D0(Unit_14027D6D0*); // 0x000000014027D6D0
struct Inventory{unsigned signature;char p4[0xC];Unit* first;};
inline int InventoryFlag(Unit* unit){if(!unit||unit->type!=4)return 0;auto record=sub_000000014025BCE0(unit->version,unit->classId);if(!record)return 0;return record->data[0x147];}
__forceinline int Stat(Unit* unit,int id){if(!unit)return 0;auto list=unit->stats;if(!list)return 0;auto record=sub_00000001400F94C0(unit->version,id);if(!record)return 0;return sub_0000000140250F10(list,id<<16,(StatRecord*)record);}
inline Unit* ToItem(Unit* unit){if(!unit||unit->type!=4)return nullptr;return unit;}
inline Link* ItemLink(Unit* unit){if(!unit||unit->type!=4||!unit->item)return nullptr;return &unit->item->link;}
// Non-original physical inventory/item/stat prefixes; embedded link accessor copied actual verified iterator model35CF20.
// 0x000000014026E7D0
void sub_000000014026E7D0(Unit* item,int stat,int* total){*total=0;if(!item||item->type!=4)return;int present=InventoryFlag(item),zero=0;/* Non-original DWORD equality boundary retains the observed optional record-byte phi. */if(memcmp(&present,&zero,4)!=0){auto inventory=(Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)item);if(inventory&&inventory->signature==0x1020304){for(auto current=inventory->first;current;){auto selected=current;if(current->type!=4)selected=nullptr;if(item->mode==1)*total+=Stat(selected,stat);auto link=ItemLink(current);if(!link)break;current=link->next;}}}}


