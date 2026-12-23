#include "D2Assert.h"
struct Unit;struct Property{int id,layer,min,max;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs source-proven property/unit views, same complete eleven-slot helper. Complete existing source/current-body audit proves incoming secondslot unconsumed, semantic identity not asserted.
struct Tables{char gap[0x11f0];int count;};struct D2DataTablesSlotStrc{Tables*t;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs same actual sixteen-byte data bank slot, consumed skills-count11F0 only.
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->count;}
// Full primary ItemMods.cpp2147, source-anchored actual ordinal9. Non-original physical ignored-slot carrier passes actual observed RDX low32 rolled-value bits; no original pointer meaning, no memory access, no omitted formal. Full2D1180 source and current incoming audit prove this slot unused.

using PhysicalAdd=int(*)(unsigned char,unsigned,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int);
// Non-original explicit Win64 physical-call view: the second unused slot is zeroextended32 in this current caller, all other slots and canonical declaration unchanged.
// 0x00000001402D2380
int ITEMMODS_PropertyFunc09(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit*target){if(!property)return 0;int result=value;if(!value){result=sub_00000001402D1030(item,property->min,property->max);if(!result)return 0;}int skill=property->layer;if(skill>=0&&skill<Count(version))return reinterpret_cast<PhysicalAdd>(ITEMMODS_AddPropertyToItemStatList)(version,static_cast<unsigned>(result),unit,item,property,set,stat,skill,result,state,flags);return 0;}


