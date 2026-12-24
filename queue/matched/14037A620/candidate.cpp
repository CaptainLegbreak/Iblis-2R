#include <algorithm>
// non-original: named partial record view for the proved prerequisite, three state IDs, and four formulas.
struct Record_140214DE0{char pad[0x98];short prerequisite;char pad2[4];short states[3];unsigned formulas[4];};
struct Record_140180910;struct Record_1400DD5D0;struct Object_1401B5340;
struct Game{char pad[0x106];unsigned char version;};struct Unit{int type,id;};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x140214DE0
Record_140180910* sub_0000000140180910(unsigned char,int); // 0x140180910
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int sub_000000014028D990(unsigned char,Object_1401B5340*,void*,unsigned); // 0x14028D990
// 0x14037A620
bool sub_000000014037A620(Game* game,Object_1401B5340* owner,Unit* unit){int id=-1;if(unit)id=unit->id;auto record=sub_0000000140214DE0(game->version,id);if(!record)return false;if(sub_000000014028D990(game->version,owner,unit,record->formulas[3])>0){if(!sub_0000000140180910(game->version,record->prerequisite))return false;}return std::any_of(record->states,record->states+3,[&](short& state){auto found=sub_00000001400DD5D0(game->version,state);auto i=&state-record->states;return found&&sub_000000014028D990(game->version,owner,unit,record->formulas[i]);});}
