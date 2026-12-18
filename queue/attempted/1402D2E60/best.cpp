struct Unit;struct Property{int id,layer,min,max;};
int sub_00000001402D1180(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs source-proven typed property/unit views for canonical eleven-slot game helper; actual ABI retained.
int sub_00000001402D1990(unsigned char,int,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int,Unit*); // 0x00000001402D1990
// Codex ITEMMODS_PropertyFunc16, Source/D2Common/ITEMS/ItemMods.cpp2445 (0065F9D0); positively identified by exact property dispatch table index16 at14163D760. D2R adds dataset leading byte; actual general helper reservedsecondslot retained.
// 0x00000001402D2E60
int sub_00000001402D2E60(unsigned char version,int type,Unit* unit,Unit* item,const Property* property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit* target){if(!property)return 0;const int result=property->max;if(stat==22)sub_00000001402D1990(version,type,unit,item,property,set,22,0,result,state,flags,target);else sub_00000001402D1180(version,nullptr,unit,item,property,set,stat,0,result,state,flags);return result;}
