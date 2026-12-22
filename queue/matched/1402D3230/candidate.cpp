struct Unit;struct Property{int id,layer,min,max;};
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs same complete eleven-slot ordinary property ABI. Complete current source/incoming audit proves slot2 unread, canonicalvoid* retained.
using PhysicalAdd=int(*)(unsigned char,int,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int);
// non-original explicit Win64 physical call view: second unused slot receives actual signed16layer promoted to EDX, exactly native+47. All eleven slots retained; same signed layer is actualarg9, no invented meaning/omission/clobber.
// Complete primary ItemMods2533 Property36, source-anchoredtable36. Fresh actualUnusedRDX audit/new9+15+16 source packet supplies mechanism absent earlierpointer-context attempt.
// 0x1402D3230
int ITEMMODS_PropertyFunc36(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit*target){if(!property)return 0;int rolled=sub_00000001402D1030(item,property->min,property->max);int signedLayer=static_cast<short>(layer);return reinterpret_cast<PhysicalAdd>(ITEMMODS_AddPropertyToItemStatList)(version,signedLayer,unit,item,property,set,stat,static_cast<unsigned short>(rolled),signedLayer,state,flags);}
