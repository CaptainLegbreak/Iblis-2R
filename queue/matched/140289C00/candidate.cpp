struct Unit{int type;};struct Property{int id,layer,min,max;};
void sub_0000000140283E90(unsigned char,Unit*,int); // 0x0000000140283E90
int sub_0000000140287710(void*,int,int); // 0x0000000140287710
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x0000000140287860
// iblis: differs source-proven property/unit views, same complete eleven-slot ordinary property helper.
int sub_000000014020FB70(Unit*); // 0x000000014020FB70
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs actual submitted254410 definition proves fourth unsignedshort layer; majority int declarations are weaker caller views.
// Full primary ItemMods2569 PropertyFunc13 with all12currentinputs and11General inputs preserved.
// 0x140289C00
int ITEMMODS_PropertyFunc13(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,short stat,int layer,int value,int state,int flags,Unit*target){if(!property||!item)return 0;if(item->type==4&&type==1)sub_0000000140283E90(version,item,stat);int resultValue=sub_0000000140287710(item,property->min,property->max);int result=ITEMMODS_AddPropertyToItemStatList(version,nullptr,unit,item,property,set,stat,0,resultValue,state,flags);if(result){int durability=sub_000000014020FB70(item);if(durability>0)STATLIST_SetUnitStat(item,72,durability,0);return result;}return 0;}
