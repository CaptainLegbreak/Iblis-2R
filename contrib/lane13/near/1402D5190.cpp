struct StatList;struct StatRecord;struct Record_1400F94C0;struct Record_1402B5AA0{char pad[0x80];int multiplier,divisor,limit;};
struct Unit{char pad[0x88];StatList* stats;char tail[0x12d];unsigned char version;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
Record_1402B5AA0* sub_00000001402B5AA0(unsigned char,int,int,int); // 0x00000001402B5AA0
inline int Level(Unit* unit){if(!unit)return 0;auto stats=unit->stats;if(!stats)return 0;auto record=sub_00000001400F94C0(unit->version,12);if(!record)return 0;return sub_0000000140250F10(stats,0xc0000,(StatRecord*)record);}
// 0x00000001402D5190
int sub_00000001402D5190(Unit* unit,int alt,int id){int level=Level(unit);auto record=sub_00000001402B5AA0(unit?unit->version:0,alt,id,level);int multiplier,divisor,limit;divisor=(divisor>1)?divisor:1;if(record){divisor=record->divisor;
multiplier=record->multiplier;limit=record->limit;}else{limit=50000;multiplier=15;divisor=2;}int value=level*level/divisor*multiplier;return value<limit?value:limit;}

