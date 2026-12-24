struct Monster{char pad[0x1a];unsigned char flags;};
struct D2UnitStrc{int dwUnitType;int dwClassId;int id,mode;Monster*data;char pad18[0x10c];unsigned flags;char pad128[0x95];unsigned char version;};
struct Record_1400670E0{char pad[0x3c];union{unsigned flags;struct{unsigned char lowFlags,flags2;};};};
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
inline int Special(D2UnitStrc*u){if(u->dwUnitType==0)return 1;if(u->dwUnitType==1){auto r=sub_00000001400670E0(u->version,u->dwClassId);if(r)return static_cast<unsigned char>(r->flags)&0x40;}return 0;}
inline int Alternate(D2UnitStrc*u){if(u->dwUnitType==1){auto r=sub_00000001400670E0(u->version,u->dwClassId);if(r&&r->flags&0x80)return 1;}return 0;}
inline int Boss(D2UnitStrc*u){if(u->dwUnitType==1&&u->data)return (u->data->flags&14)!=0;return 0;}
// 0x000000014043F6A0
int sub_000000014043F6A0(D2UnitStrc*source,D2UnitStrc*unit){if(!unit||source==unit||unit->dwUnitType!=1||unit->flags&0x10000||unit->mode==0||unit->mode==12)return 0;auto r=sub_00000001400670E0(source?source->version:0,unit->dwClassId);if(!r||r->flags2&1||!(r->flags2&0x80))return 0;return Special(unit)||Alternate(unit)||Boss(unit);}
