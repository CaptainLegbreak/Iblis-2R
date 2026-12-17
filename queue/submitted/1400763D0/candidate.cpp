struct Unit_1400763D0{unsigned type,id;char gap[4];int mode;char unknown[0x114];unsigned flags;char tail[0x95];unsigned char version;};
struct Linked_14006CB50{char unknown[6];unsigned char flags;};
Linked_14006CB50* sub_000000014006CB50(unsigned char,int); // 0x000000014006CB50
struct D2TxtRecord_000000014029C050{char unknown[0x162];unsigned char flags;};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
inline unsigned MonsterFlags_1400763D0(Linked_14006CB50* record,unsigned mask){if(!record)return 0;return record->flags&mask;}
// Inferred unit terminal-mode predicate with actual nullable monster-record mask accessor.
// 0x00000001400763D0
int sub_00000001400763D0(Unit_1400763D0* unit){if(!unit)return 0;int mode=unit->mode;unsigned char version=unit->version;switch(unit->type){case 0:if(mode==17)return 1;break;case 1:if(MonsterFlags_1400763D0(sub_000000014006CB50(version,unit->id),16))break;if(mode==12)return 1;break;case 2:{auto record=sub_000000014029C050(version,unit->id);unsigned char flags=record->flags;if(flags&2)return 1;if(mode==2&&(flags&1))return 1;break;}case 3:if(unit->flags&0x10000)return 1;break;case 4:if(mode==3)return 1;break;}return 0;}
