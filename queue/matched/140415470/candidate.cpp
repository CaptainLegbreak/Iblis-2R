struct D2GameStrc;struct D2UnitStrc;
// non-original: retain observed16-byte alignment of the initialized pointer pair; the record is 0x70 bytes, its last 0x50 are not read here.
// noalias (non-original) on the callees: the link had their bodies and knew what they change.
struct alignas(16) SearchArgs{D2UnitStrc* first;D2UnitStrc* second;char unknown[8];int distance,alternative;char rest[80];};
__declspec(noalias) int sub_0000000140413860(D2GameStrc*,D2UnitStrc*,int,int,D2UnitStrc**,int*); // 0x140413860
struct Game;struct Unit;
void sub_0000000140414A50(Game*,Unit*,void*,void*,int); // 0x140414A50
int sub_0000000140413680(D2GameStrc*,D2UnitStrc*,D2UnitStrc**,int*,D2UnitStrc*,int); // 0x140413680
int sub_0000000140283680(D2UnitStrc*,D2UnitStrc*,int,int*); // 0x140283680
// Adapted from D2MOO AIUTIL_SelectAiTargetWithCollisionCheck005DDC30; D2R search callback5, leading Game argument in alternative chooser and fourth melee argument are observed ABI changes.
// 0x140415470
D2UnitStrc* sub_0000000140415470(D2GameStrc* game,D2UnitStrc* unit,int* distance,int* melee){D2UnitStrc* target;int value;if(!sub_0000000140413860(game,unit,0,1,&target,&value)){SearchArgs arg;arg.first=nullptr;arg.second=nullptr;arg.distance=0x7fffffff;arg.alternative=0x7fffffff;sub_0000000140414A50(reinterpret_cast<Game*>(game),reinterpret_cast<Unit*>(unit),&arg,nullptr,5);if(sub_0000000140413680(game,unit,&arg.first,&arg.distance,arg.second,arg.alternative)){target=arg.second;value=arg.alternative;}else{target=arg.first;value=arg.distance;}}if(!target){if(melee)*melee=0;if(distance)*distance=0x7fffffff;return nullptr;}if(melee)*melee=sub_0000000140283680(unit,target,0,nullptr);if(distance)*distance=value;return target;}
