struct Unit;struct Property{int id,layer,min,max;};
int sub_0000000140287710(void*,int,int); // 0x0000000140287710
struct Object2D22D0;
int ITEMMODS_AddPropertyToItemStatList(unsigned char version, void* reserved, Unit* unit, Unit* item, const Property* property, int set, unsigned short stat, unsigned short layer, int value, int state, int flags);   // 0x0000000140287860
// An item property function: rolls the property's value and adds it as a stat.
// 0x0000000140289AA0
int sub_0000000140289AA0(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit*target){if(!property)return 0;int rolled=sub_0000000140287710(item,property->min,property->max);return ITEMMODS_AddPropertyToItemStatList(version, nullptr, (Unit*)unit, (Unit*)item, (const Property*)(reinterpret_cast<Object2D22D0*>(const_cast<Property*>(property))), set, stat, static_cast<unsigned short>(property->layer), rolled, state, flags);}
