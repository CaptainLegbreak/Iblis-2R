struct Unit;struct Property{int id,layer,min,max;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int sub_00000001402D1180(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs source-proven typed property/unit views for canonical eleven-slot game helper; actual ABI retained.
int sub_00000001402D1990(unsigned char,int,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int,Unit*); // 0x00000001402D1990
// Primary Codex ITEMMODS_PropertyFunc10, ItemMods.cpp2189 marker0065F3F0; exact propertydispatch14163D760 index10 identifies current target. Actual skill-layer arithmetic, full11-slot canonical AddProperty ABI retained.
// 0x00000001402D2540
int sub_00000001402D2540(unsigned char version,int type,Unit* unit,Unit* item,const Property* property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit* target){if(!property)return 0;int nMin=value;if(!value){nMin=sub_00000001402D1030(item,property->min,property->max);if(!nMin)return 0;}const int skillLayer=property->layer%3+8*(property->layer/3);return sub_00000001402D1180(version,nullptr,unit,item,property,set,stat,static_cast<unsigned short>(skillLayer),nMin,state,flags);}
