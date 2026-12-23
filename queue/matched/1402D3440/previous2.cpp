struct Unit{int type;};struct Property{int id,layer,min,max;};
void sub_00000001402CD800(unsigned char,Unit*,int); // 0x00000001402CD800
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs source-proven property/unit views, same complete eleven-slot ordinary property helper.
int sub_0000000140256330(Unit*); // 0x0000000140256330
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs actual submitted254410 definition proves fourth unsignedshort layer; majority int declarations are weaker caller views.
// Full primary ItemMods2569 PropertyFunc13 with all12currentinputs and11General inputs preserved.
// 0x1402D3440
int ITEMMODS_PropertyFunc13(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,short stat,int layer,int value,int state,int flags,Unit*target){if(!property||!item)return 0;if(item->type==4&&type==1)sub_00000001402CD800(version,item,stat);int resultValue=sub_00000001402D1030(item,property->min,property->max);int result=ITEMMODS_AddPropertyToItemStatList(version,nullptr,unit,item,property,set,stat,0,resultValue,state,flags);if(result){int durability=sub_0000000140256330(item);if(durability>0)sub_0000000140254410(item,72,durability,0);return result;}return 0;}
