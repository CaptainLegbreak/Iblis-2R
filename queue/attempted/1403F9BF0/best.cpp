struct D2GameStrc;struct D2UnitStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x000000014032BC80
void sub_000000014032A3A0(D2GameStrc*,D2UnitStrc*); // 0x000000014032A3A0
struct Data{char prefix[0xC];unsigned short kind;char gapE[0x22];int count;};
struct D2UnitStrc{unsigned type;char gap4[0xC];Data* data;char gap18[0xD0];int ownerType,ownerId;char gapF0[0x38];unsigned flags2;};
inline D2UnitStrc* FlaggedOwner(D2GameStrc* game,D2UnitStrc* unit){if(!(unit->flags2&0x400))return nullptr;return sub_000000014032BC80(game,unit->ownerType,unit->ownerId);}
inline D2UnitStrc* Owner(D2GameStrc* game,D2UnitStrc* unit){if(unit)return FlaggedOwner(game,unit);return nullptr;}
inline int* Counter(D2UnitStrc* unit){if(!unit||unit->type!=3||!unit->data)return nullptr;return &unit->data->count;}
inline void SetCount(D2UnitStrc* unit,int value){if(unit&&unit->type==3&&unit->data)unit->data->count=value;}
// Inferred owned missile/object countdown release; counter update occurs only while remaining positive.
// 0x00000001403F9BF0
int sub_00000001403F9BF0(D2GameStrc* game,D2UnitStrc* unit,D2UnitStrc* expected){if(Owner(game,unit)==expected&&unit&&unit->type==3&&unit->data&&unit->data->kind==51){auto count=Counter(unit);if(count){int remaining=static_cast<int>(static_cast<unsigned>(*count)-1u);if(remaining>0){unit->data->count=remaining;return 0;}}sub_000000014032A3A0(game,unit);}return 0;}



