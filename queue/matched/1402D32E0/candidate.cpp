struct Unit;struct Property{int id,layer,min,max;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
struct Object2D22D0;
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,void*,void*,Object2D22D0*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// An item property function: rolls the property's value and adds it as a stat.
// 0x00000001402D32E0
int sub_00000001402D32E0(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit*target){if(!property)return 0;int rolled=sub_00000001402D1030(item,property->min,property->max);return ITEMMODS_AddPropertyToItemStatList(version,nullptr,unit,item,reinterpret_cast<Object2D22D0*>(const_cast<Property*>(property)),set,stat,static_cast<unsigned short>(property->layer),rolled,state,flags);}
