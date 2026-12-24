// Non-original monster component/group prefixes and existing flag accessors, preserving separate flag publications and their alias checks.
struct Monster{char p[0x1a];unsigned short flags;char p1c[4];unsigned char components[9];char p29[7];unsigned char flags30;char p31[0x43];int group;};struct Unit{int type;char p4[0xc];Monster* monster;};struct Group{char p[0x2d4];int count;};struct Context{char p[0x1d0];Group* groups[1];};struct D2ActiveRoomStrc;
int sub_000000014020F240(Unit*); // 0x000000014020F240
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs same observed Unit prefix as canonical D2UnitStrc.
void sub_00000001403DAC10(Unit*); // 0x00000001403DAC10
void sub_00000001403DACD0(Unit*); // 0x00000001403DACD0
inline Monster* Data(Unit* unit){if(unit&&unit->type==1)return unit->monster;return nullptr;}
inline bool Flag(Unit* unit,unsigned mask){auto data=Data(unit);return data&&(data->flags&mask);}
inline void Set(Unit* unit,unsigned short mask){auto data=Data(unit);if(data)data->flags|=mask;}
// 0x00000001403E0970
void sub_00000001403E0970(Context* context,Unit* unit){if(!unit||unit->type!=1)return;auto data=Data(unit);auto components=data?data->components:nullptr;if(!components)return;if(Flag(unit,4))return;data=Data(unit);if(!(data&&(data->flags30&2))){data=Data(unit);int group=0;if(data)group=data->group;auto owner=context->groups[group];if(owner&&!Flag(unit,8)&&sub_000000014020F240(unit)!=2)++owner->count;}Set(unit,8);Set(unit,5);for(int i=0;i<9;++i){if(!components[i]){components[i]=0x10;UNITS_GetRoom(unit);sub_00000001403DAC10(unit);sub_00000001403DACD0(unit);return;}}}
