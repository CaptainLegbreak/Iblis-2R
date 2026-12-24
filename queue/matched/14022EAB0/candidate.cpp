struct StatList;struct StatRecord;struct Record_1400DD5D0{char aData[0x144];};struct Unit{char pad[0x88];StatList* stats;char tail[0x12d];unsigned char version;};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
void SetStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs actual submitted254410 definition takes unsignedshort layer; older opaque declarations useint.
int sub_000000014022B9A0(Unit*); // 0x000000014022B9A0
inline int Get(Unit* unit,int stat){auto list=unit->stats;if(!list)return 0;auto record=sub_00000001400DD5D0(unit->version,stat);if(!record)return 0;return GetTotal(list,stat<<16,(StatRecord*)record);}
// 0x000000014022EAB0
int sub_000000014022EAB0(Unit* unit){if(!unit)return 0;if(Get(unit,70)>0)return 1;if(Get(unit,125)){SetStat(unit,70,0,0);return 1;}if(sub_000000014022B9A0(unit)<=0)return 1;return 0;}
