#include <algorithm>
struct Owner{char unknown[0x106];unsigned char version;};
struct Unit{int type,id;void*unknown;struct Item*item;};
struct Item{char unknown[6];short count;};
struct Record_1400DD730 {char unknown[0x5c];int special;char gap[0x15d-0x60];unsigned char size;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
int sub_00000001403F5840(Owner*,Unit*,unsigned); // 0x00000001403F5840
int sub_00000001403F5550(Owner*,Unit*,unsigned,int); // 0x00000001403F5550
inline unsigned GetId(Unit* unit){if(!unit)return ~0u;return unit->id;}
inline int GetCount(Unit* unit){if(unit && unit->type==3 && unit->item)return unit->item->count;return 0;}
// Inferred item capacity dispatch; original helper identity unknown.
// 0x0000000140402640
int sub_0000000140402640(Owner*self,Unit*unit){auto record=sub_00000001400DD730(self->version,GetId(unit));if(!record)return 2;unsigned size=std::max(record->size,(unsigned char)1);if(record->special>0)return sub_00000001403F5840(self,unit,size);int count=GetCount(unit);count=std::max(count,1);return sub_00000001403F5550(self,unit,size,count);}


