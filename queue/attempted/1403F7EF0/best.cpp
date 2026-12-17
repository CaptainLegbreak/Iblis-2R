struct D2GameStrc{char pad[0x106];unsigned char version;};struct MissileData{char pad[0xc];short skill,level;};struct D2UnitStrc{int type,id;char pad8[8];MissileData*data;char pad18[0xd0];int ownerType,ownerId;char padF0[0x38];unsigned flags;};struct Record_1400DD730{char pad[0x70];int params[16];};struct Record_1401B7560{char pad[0x190];int formulas[16];};struct Object_1402019A0;
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
inline int SkillId(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->skill;return 0;}inline int SkillLevel(D2UnitStrc*u){if(u&&u->type==3&&u->data)return u->data->level;return 0;}
inline D2UnitStrc* Owner(D2GameStrc*g,D2UnitStrc*u){if(!u||!(u->flags&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
__forceinline int SkillFallback(D2GameStrc*game,D2UnitStrc*missile,int slot,int value){int id=SkillId(missile);auto skill=sub_000000014006CD90(game->version,id);if(!skill||!missile)return value;int level=SkillLevel(missile);auto owner=Owner(game,missile);if(!owner)return value;return sub_00000001402C1610(game->version,reinterpret_cast<Object_1402019A0*>(owner),skill->formulas[slot],id,level);}
// 0x00000001403F7EF0
int sub_00000001403F7EF0(D2GameStrc*game,D2UnitStrc*missile,int slot){auto record=sub_00000001400DD730(game->version,missile?missile->id:-1);if(!record)return 0;int value=record->params[slot];if(value>0)return value;return SkillFallback(game,missile,slot,value);}
