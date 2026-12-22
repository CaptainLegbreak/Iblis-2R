struct Unit;struct Property{int id,layer,min,max;};
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs same complete eleven-slot ordinary property ABI. Complete current body/source audit proves slot2 unconsumed; no semantic pointer meaning asserted.
int sub_00000001402D1650(unsigned char,int,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int,Unit*); // 0x00000001402D1650
// Non-original explicit Win64 physical-call view: only ignored secondslot receives zeroextended actual incoming stat bits, which native EDX retains on the general branch. All eleven slots retained, canonical declaration unchanged; complete source/current audit of2D1180 proves no incomingRDX use.
using PhysicalAdd=int(*)(unsigned char,unsigned short,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int);
// Full primary ItemMods2423 Property15, source-anchoredtable ordinal15. Current incoming stat zeroextends AX unlike03/04 signextended view; no value interpretation beyond actual ushort protocol.
// 0x1402D2D70
int ITEMMODS_PropertyFunc15(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit*target){if(!property)return 0;int result=property->min;if(stat==21)sub_00000001402D1650(version,type,unit,item,property,set,21,0,result,state,flags,target);else reinterpret_cast<PhysicalAdd>(ITEMMODS_AddPropertyToItemStatList)(version,stat,unit,item,property,set,stat,0,result,state,flags);return result;}
