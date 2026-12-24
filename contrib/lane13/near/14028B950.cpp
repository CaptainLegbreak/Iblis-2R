struct StatList;struct StatRecord;struct Record_1400DD5D0;struct Record_14026DD20{char pad[0x80];int multiplier,divisor,limit;};
struct Unit{char pad[0x88];StatList* stats;char tail[0x12d];unsigned char version;};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
Record_14026DD20* sub_000000014026DD20(unsigned char,int,int,int); // 0x000000014026DD20
inline int Level(Unit* unit){if(!unit)return 0;auto stats=unit->stats;if(!stats)return 0;auto record=sub_00000001400DD5D0(unit->version,12);if(!record)return 0;return sub_000000014020BB70(stats,0xc0000,(StatRecord*)record);}
// 0x000000014028B950
int sub_000000014028B950(Unit* unit,int alt,int id){int level=Level(unit);auto record=sub_000000014026DD20(unit?unit->version:0,alt,id,level);int multiplier,divisor,limit;divisor=(divisor>1)?divisor:1;if(record){divisor=record->divisor;
multiplier=record->multiplier;limit=record->limit;}else{limit=50000;multiplier=15;divisor=2;}int value=level*level/divisor*multiplier;return value<limit?value:limit;}

