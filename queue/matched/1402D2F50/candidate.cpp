struct Unit;struct Property{int id,layer,min,max;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs source-proven typed property/unit views for canonical eleven-slot game helper; actual ABI retained.
int sub_00000001402D1990(unsigned char,int,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int,Unit*); // 0x00000001402D1990
// Codex ITEMMODS_PropertyFunc17, Source/D2Common/ITEMS/ItemMods.cpp2465 (0065FA40). D2R adds dataset leading byte; actual general helper reservedsecondslot retained.
// 0x00000001402D2F50
int sub_00000001402D2F50(unsigned char version,int type,Unit* unit,Unit* item,const Property* property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit* target){if(!property)return 0;int result=property->layer;if(!result){result=sub_00000001402D1030(item,property->min,property->max);if(!result)return 0;}if(stat==22)sub_00000001402D1990(version,type,unit,item,property,set,22,0,result,state,flags,target);else ITEMMODS_AddPropertyToItemStatList(version,nullptr,unit,item,property,set,stat,0,result,state,flags);return result;}
