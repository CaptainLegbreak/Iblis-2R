struct Object2D22D0{char p0[8];int x,y;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
struct Unit;
struct Property;
int ITEMMODS_AddPropertyToItemStatList(unsigned char version, void* reserved, Unit* unit, Unit* item, const Property* property, int set, unsigned short stat, unsigned short layer, int value, int state, int flags);   // 0x00000001402D1180
// Non-original observed eleven-slot wrapper ABI; second and eighth incoming slots unused, fifth object and ninth scalar select generated coordinate value.
// 0x00000001402D22D0
int sub_00000001402D22D0(unsigned char version,void* unused,void* a,void* b,Object2D22D0* object,int p,unsigned short q,void* unused8,int value,int r,int s){if(!object)return 0;if(!value)value=sub_00000001402D1030(b,object->x,object->y);return ITEMMODS_AddPropertyToItemStatList(version, nullptr, (Unit*)a, (Unit*)b, (const Property*)object, p, q, 0, value, r, s);}
