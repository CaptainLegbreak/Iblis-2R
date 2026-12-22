
struct Unit;struct Property{int id,layer,min,max;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs source-proven property/unit views, same complete eleven-slot helper. Complete existing source/current-body audit proves incoming secondslot unconsumed, semantic identity not asserted.
using PhysicalAdd=int(*)(unsigned char,unsigned,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int);
// Complete primary ItemMods.cpp2175 Prop24, source-anchored table24. ActualEDX is zeroextended layerDWORD; complete2D1180 source/incoming audit proves this physical secondslot unconsumed. Non-original Win64 unsigned32 call view preserves all11 real outgoing slots and their exact registerbits, canonical declaration retained.
// 0x00000001402D2490
int ITEMMODS_PropertyFunc24(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit*target){if(!property)return 0;if(!value)value=sub_00000001402D1030(item,property->min,property->max);int propertyLayer=property->layer;return reinterpret_cast<PhysicalAdd>(ITEMMODS_AddPropertyToItemStatList)(version,static_cast<unsigned>(propertyLayer),unit,item,property,set,stat,propertyLayer,value,state,flags);}

