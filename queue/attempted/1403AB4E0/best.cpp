#include <cstring>
// Non-original observed monster-change argument record and unit/data prefixes.
struct Game{char pad[0x106];unsigned char version;};struct MonsterData{char pad[0x1a];unsigned char flags;};struct Unit{int type,id,guid;char pC[4];MonsterData* data;};struct D2ActiveRoomStrc;struct D2UnitStrc;struct Record_14006CAE0{char aData[0x1fc];};
struct ChangeArgs{unsigned short flags,pad2;unsigned pad4;void* extra;};
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
void sub_00000001403AAC60(Game*,Unit*); // 0x00000001403AAC60
void sub_00000001403AA350(Game*,D2ActiveRoomStrc*,Unit*,int,ChangeArgs*); // 0x00000001403AA350
void sub_000000014027F320(Unit*,int); // 0x000000014027F320
inline bool Champion(Unit* unit){int type=unit->type,monster=1;/* non-original DWORD equality boundary preserves separate native trait checks. */if(memcmp(&type,&monster,4)!=0||!unit->data)return false;return (unit->data->flags&15)!=0;}
inline bool Unique(Unit* unit){if(unit->type!=1||!unit->data)return false;return (unit->data->flags&16)!=0;}
// 0x00000001403AB4E0
int sub_00000001403AB4E0(Game* game,Unit* unit,int id,int mode){if(!unit||unit->type!=1)return 0;auto record=sub_000000014006CAE0(game->version,id);if(!record||!(record->aData[0x3f]&2))return 0;auto room=UNITS_GetRoom((D2UnitStrc*)unit);int guid=unit->guid;ChangeArgs args;args.flags=0;args.extra=nullptr;if(Champion(unit))args.flags|=0x100;if(Unique(unit))args.flags|=0x200;sub_00000001403AAC60(game,unit);unit->id=id;sub_00000001403AA350(game,room,unit,guid,&args);sub_000000014027F320(unit,mode);return 1;}
