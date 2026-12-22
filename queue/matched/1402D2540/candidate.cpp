
struct Unit;struct Property{int id,layer,min,max;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs source-proven property/unit views, same complete eleven-slot helper. Complete existing source/current-body audit proves incoming secondslot unconsumed, semantic identity not asserted.
using PhysicalAdd=int(*)(unsigned char,unsigned short,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int);
// Complete primary ItemMods.cpp2191 PropertyFunc10. Non-original Win64 ignoredslot physicalushort view preserves actual computed packedskill low16DX; native leaves that value inDX before full eleven-slot AddProperty call. Canonical unusedpointer declaration retained; full currentcallee audit proves slotnotconsumed. No original type/meaning claimed.
// 0x00000001402D2540
int ITEMMODS_PropertyFunc10(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit*target){if(!property)return 0;int result=value;if(!value){result=sub_00000001402D1030(item,property->min,property->max);if(!result)return 0;}int skillLayer=property->layer%3+8*(property->layer/3);return reinterpret_cast<PhysicalAdd>(ITEMMODS_AddPropertyToItemStatList)(version,static_cast<unsigned short>(skillLayer),unit,item,property,set,stat,static_cast<unsigned short>(skillLayer),result,state,flags);}
