struct Game {char pad[0x106];unsigned char version;};
struct Unit {int type,id;};
struct Record_1400DD730 {char pad[0x10c];unsigned char kind;char tail[0x1cc-0x10d];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
struct Damage {int values[76];};
// Non-original indexed view names only the proved DWORD damage destinations.
inline unsigned char Kind(Game* game,Unit* missile){auto r=sub_00000001400DD730(game->version,missile->id);return r?r->kind:0;}
// 0x00000001403F0E40
void sub_00000001403F0E40(Game* game,Unit* missile,void*,Damage* damage,int amount){if(missile){auto kind=Kind(game,missile);switch(kind){case 0:damage->values[6]+=amount;break;case 1:damage->values[8]+=amount;break;case 2:damage->values[11]+=amount;break;case 3:damage->values[12]+=amount;break;case 4:damage->values[13]+=amount;break;case 5:damage->values[14]+=amount;break;case 6:damage->values[72]+=amount;break;case 7:damage->values[73]+=amount;break;case 8:damage->values[74]+=amount;break;case 9:damage->values[75]+=amount;break;case 11:damage->values[9]+=amount;break;case 12:damage->values[13]=amount;break;}}}
