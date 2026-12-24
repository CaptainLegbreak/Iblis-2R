struct Unit{int type;};struct Property{int id,layer,min,max;};
void sub_0000000140283E90(unsigned char,Unit*,int); // 0x0000000140283E90
int sub_0000000140287710(void*,int,int); // 0x0000000140287710
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x0000000140287860
// iblis: differs source-proven property/unit views, same complete eleven-slot ordinary property helper.
// Full primary ItemMods.cpp PropertyFunc03; source-anchored table ordinal and every ordinary callee role corroborated. Modern dataset leading formal retained; actual native signedshort stat expansion preserved.
// 0x0000000140287B80
int ITEMMODS_PropertyFunc03(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,short stat,int layer,int value,int state,int flags,Unit*target){if(!property)return 0;if(item&&item->type==4&&type==1)sub_0000000140283E90(version,item,stat);int result=value;if(!value)result=sub_0000000140287710(item,property->min,property->max);return ITEMMODS_AddPropertyToItemStatList(version,nullptr,unit,item,property,set,stat,0,result,state,flags);}
