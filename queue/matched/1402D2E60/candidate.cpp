struct Unit;struct Property{int id,layer,min,max;};
int ITEMMODS_AddPropertyToItemStatList(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs same complete eleven-slot ordinary property ABI. Complete current body/source audit proves slot2 unconsumed; no semantic pointer meaning asserted.
int sub_00000001402D1990(unsigned char,int,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int,Unit*); // 0x00000001402D1990
// Non-original explicit Win64 physical-call view: only ignored secondslot receives zeroextended actual incoming stat bits, which native EDX retains on the general branch. All eleven slots retained, canonical declaration unchanged; complete source/current audit of2D1180 proves no incomingRDX use.
using PhysicalAdd=int(*)(unsigned char,unsigned short,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int);
// Full primary ItemMods2444 Property16, source-anchoredtable ordinal16. Current incoming stat zeroextends AX unlike03/04 signextended view; no value interpretation beyond actual ushort protocol.
// 0x1402D2E60
int ITEMMODS_PropertyFunc16(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit*target){if(!property)return 0;int result=property->max;if(stat==22)sub_00000001402D1990(version,type,unit,item,property,set,22,0,result,state,flags,target);else reinterpret_cast<PhysicalAdd>(ITEMMODS_AddPropertyToItemStatList)(version,stat,unit,item,property,set,stat,0,result,state,flags);return result;}
