struct D2GameStrc{char pad[0x106];unsigned char version;};struct Data{char pad[12];short skill,level;};
struct D2UnitStrc{int type,kind;char pad[8];Data* data;char pad2[0xd0];int ownerType,ownerId;char pad3[0x38];unsigned flags;int value;char pad4[0x14];int mode;};struct Object_1402019A0;
struct Record_1400DD730{char pad[0x9c];int value;};struct Record_1401B7560{char pad[0x194];int formula;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x1403772D0
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
inline int GetSkill(D2UnitStrc* unit){if(unit&&unit->type==3){auto data=unit->data;if(data)return data->skill;}return 0;}
inline int GetLevel(D2UnitStrc* unit){if(unit&&unit->type==3){auto data=unit->data;if(!data)return 0;return data->level;}return 0;}
// 0x140400880
void sub_0000000140400880(D2GameStrc* game,D2UnitStrc* source,void*,D2UnitStrc* target){int kind;if(!source)kind=-1;else kind=source->kind;auto rec=sub_00000001400DD730(game->version,kind);if(!rec)return;int value=rec->value;if(value<=0){short skill=(short)GetSkill(source);auto skillrec=sub_000000014006CD90(game->version,skill);if(skillrec){int level=GetLevel(source);D2UnitStrc* owner=nullptr;if(source&&(source->flags&0x400))owner=sub_00000001403772D0(game,source->ownerType,source->ownerId);value=sub_00000001402C1610(game->version,reinterpret_cast<Object_1402019A0*>(owner),skillrec->formula,skill,level);}}target->value=value;target->mode=96;}
