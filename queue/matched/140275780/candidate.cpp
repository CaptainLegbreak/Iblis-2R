struct StatList;struct StatRecord;struct Record_1400F94C0{char aData[0x144];};struct Unit{char pad[0x88];StatList* stats;char tail[0x12d];unsigned char version;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs actual submitted254410 definition takes unsignedshort layer; older opaque declarations useint.
int sub_00000001402726B0(Unit*); // 0x00000001402726B0
inline int Get(Unit* unit,int stat){auto list=unit->stats;if(!list)return 0;auto record=sub_00000001400F94C0(unit->version,stat);if(!record)return 0;return sub_0000000140250F10(list,stat<<16,(StatRecord*)record);}
// 0x0000000140275780
int sub_0000000140275780(Unit* unit){if(!unit)return 0;if(Get(unit,70)>0)return 1;if(Get(unit,125)){sub_0000000140254410(unit,70,0,0);return 1;}if(sub_00000001402726B0(unit)<=0)return 1;return 0;}
