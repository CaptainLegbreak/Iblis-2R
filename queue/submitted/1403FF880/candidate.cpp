struct D2GameStrc{char pad[0x106];unsigned char version;};struct Data{char pad[12];short skill,level;};
struct D2UnitStrc{int type,kind;char pad[8];Data* data;char pad2[0xd0];int ownerType,ownerId;char pad3[0x38];unsigned flags;int value;char pad4[0x14];int mode;};struct Object_1402019A0;
struct Record_1400DD730{char pad[0x70];int callback;};struct Record_1401B7560{char pad[0x194];int formula;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x1403772D0
inline unsigned GetKind(D2UnitStrc* u){if(!u)return 0xFFFFFFFF;return u->kind;}
inline int GetSkill(D2UnitStrc* unit){if(unit&&unit->type==3){auto data=unit->data;if(!data)return 0;return data->skill;}return 0;}
inline int GetLevel(D2UnitStrc* unit){if(unit&&unit->type==3){auto data=unit->data;if(!data)return 0;return data->level;}return 0;}
struct Unit_14027EC60;struct Link_14027EC60;
void sub_000000014027EC60(Unit_14027EC60*,Link_14027EC60*); // 0x14027EC60
using Callback=void(*)(D2GameStrc*,D2UnitStrc*,int,int);
extern Callback g_000000014164C9F0[191]; // 0x14164C9F0
// 0x1403FF880
int sub_00000001403FF880(D2GameStrc* game,D2UnitStrc* source,Link_14027EC60* target){int kind;kind=GetKind(source);auto rec=sub_00000001400DD730(game->version,kind);if(rec){int skill=GetSkill(source);int level=GetLevel(source);if(skill>0&&level>0&&source&&(source->flags&0x400)){auto owner=sub_00000001403772D0(game,source->ownerType,source->ownerId);if(owner){if(target)sub_000000014027EC60(reinterpret_cast<Unit_14027EC60*>(source),target);int index=rec->callback;int old=source->value;if((unsigned)index<=190){auto callback=g_000000014164C9F0[index];if(callback){callback(game,source,skill,level);source->value=old;}}}}}return 1;}
