#include "D2Assert.h"
struct ItemData{char pad[0x18];unsigned flags;};
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char pad8[8];ItemData*data;char pad18[0x1a5];unsigned char tableIndex;};
struct Record_140226B90{char pad[8];unsigned char allowed;char pad9[7];unsigned char useColor;};
struct Record_140214DE0{char pad[0x12e];short type;char pad130[0x12];unsigned char color;};
Record_140226B90* sub_0000000140226B90(unsigned,int); // 0x0000000140226B90
// iblis: differs non-original full-width caller view of version register; inputs remain byte-valued, retaining the observed full ECX zero initialization.
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
int sub_0000000140227820(D2UnitStrc*); // 0x0000000140227820
inline int BaseType(D2UnitStrc*u){auto r=sub_0000000140214DE0(u->tableIndex,u->dwClassId);int type=-1;D2_ASSERT(r); type=r->type;return type;}
inline int UseColor(D2UnitStrc*u){if(u&&u->dwUnitType==4){auto r=sub_0000000140226B90(u->tableIndex,BaseType(u));// non-original: null-pointer integer carrier preserves the observed zero RAX return path.
int value=static_cast<int>(reinterpret_cast<long long>(r));if(r)value=r->useColor;return value;}return 0;}
inline int Flags(D2UnitStrc*u){if(u->dwUnitType==4&&u->data)return u->data->flags&0x400000;return 0;}
inline unsigned Version(D2UnitStrc*u){if(!u)return 0;return u->tableIndex;}
// 0x00000001402271F0
int sub_00000001402271F0(D2UnitStrc*u){int type=sub_0000000140227820(u);auto r=sub_0000000140226B90(Version(u),type);if(!r||!r->allowed||!UseColor(u))return 0;if(u->dwUnitType!=4)return 0;auto item=sub_0000000140214DE0(u->tableIndex,u->dwClassId);D2_ASSERT(item);if(!item->color)return 0;if(Flags(u))return 0;return 1;}
