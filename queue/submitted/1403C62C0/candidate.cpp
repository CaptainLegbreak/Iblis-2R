#include <algorithm>
// non-original: named partial record view for the proved prerequisite, three state IDs, and four formulas.
struct Record_14025BCE0{char pad[0x98];short prerequisite;char pad2[4];short states[3];unsigned formulas[4];};
struct Record_1401B75D0;struct Record_1400F94C0;struct Object_1402019A0;
struct Game{char pad[0x106];unsigned char version;};struct Unit{int type,id;};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x14025BCE0
Record_1401B75D0* sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_00000001402C1D60(unsigned char,Object_1402019A0*,void*,unsigned); // 0x1402C1D60
// 0x1403C62C0
bool sub_00000001403C62C0(Game* game,Object_1402019A0* owner,Unit* unit){int id=-1;if(unit)id=unit->id;auto record=sub_000000014025BCE0(game->version,id);if(!record)return false;if(sub_00000001402C1D60(game->version,owner,unit,record->formulas[3])>0){if(!sub_00000001401B75D0(game->version,record->prerequisite))return false;}return std::any_of(record->states,record->states+3,[&](short& state){auto found=sub_00000001400F94C0(game->version,state);auto i=&state-record->states;return found&&sub_00000001402C1D60(game->version,owner,unit,record->formulas[i]);});}
