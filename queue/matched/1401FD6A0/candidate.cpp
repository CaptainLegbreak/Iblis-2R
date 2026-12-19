#include "D2Assert.h"
// Complete primary ClientSkillsNec11, Items2143/821, StatsEx994. Canonical CUNIT API staysopaque.
struct Unit;struct Stats{char prefix[0x1C];int flags;char gap20[0x58];Stats*parent;char gap80[0x60];Unit*owner;};
struct ItemData{char prefix[0x18];unsigned flags;};
struct Unit{unsigned type;int cls,id,mode;ItemData*item;char gap18[0x70];Stats*stats;char gap90[0x12D];unsigned char version;};
struct Record14025BCE0{char prefix[0xE4];unsigned flags;};
Record14025BCE0*sub_000000014025BCE0(unsigned char,int); // 0x14025BCE0
// iblis: differs same actual Items-record identity, consumed bitfield E4 projection.
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Actual Unit result prefix independently corroborated matched1B7730; no body changes.
struct D2ActiveRoomStrc;
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs same actual Unit identity.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline unsigned Metal(unsigned char version,int id){auto record=sub_000000014025BCE0(version,id);D2_ASSERT(record);return record->flags&2;}
inline unsigned ItemFlag(Unit*u,unsigned flag,int unusedLine,const char*unusedFile){if(u&&u->type==4&&u->item)return u->item->flags&flag;return 0;}
inline Unit*Owner(Unit*u,int*notDynamic){if(!u){if(notDynamic)*notDynamic=0;return nullptr;}auto stats=u->stats;if(!stats){if(notDynamic)*notDynamic=0;return nullptr;}auto parent=stats->parent;if(!parent){if(notDynamic)*notDynamic=0;return nullptr;}if(parent->flags>=0){if(notDynamic)*notDynamic=0;return nullptr;}if(notDynamic)*notDynamic=!(stats->flags&0x40000000);return parent->owner;}
// 0x1401FD6A0
int sub_00000001401FD6A0(Unit*u,int unusedId,int unusedLevel){auto version=Version(u);auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(!target)return 0;if(target->type!=4)return 0;if(!Metal(version,target->cls))return 0;if(target->mode!=3)return 0;if(!ItemFlag(target,0x10,0x22C,".\\SKILLS\\SkillsNec.cpp"))return 0;if(!UNITS_GetRoom(target))return 0;if(Owner(target,nullptr))return 0;return 1;}

