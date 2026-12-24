struct D2GameStrc;struct D2UnitStrc;
// non-original: retain observed16-byte alignment of the initialized pointer pair; the record is 0x70 bytes, its last 0x50 are not read here.
// noalias (non-original) on the callees: the link had their bodies and knew what they change.
struct alignas(16) SearchArgs{D2UnitStrc* first;D2UnitStrc* second;char unknown[8];int distance,alternative;char rest[80];};
__declspec(noalias) int sub_00000001403BB480(D2GameStrc*,D2UnitStrc*,int,int,D2UnitStrc**,int*); // 0x1403BB480
struct Game;struct Unit;
void sub_00000001403BC5D0(Game*,Unit*,void*,void*,int); // 0x1403BC5D0
int sub_00000001403BB2A0(D2GameStrc*,D2UnitStrc*,D2UnitStrc**,int*,D2UnitStrc*,int); // 0x1403BB2A0
int sub_000000014023C6E0(D2UnitStrc*,D2UnitStrc*,int,int*); // 0x14023C6E0
// Adapted from D2MOO AIUTIL_SelectAiTargetWithCollisionCheck005DDC30; D2R search callback5, leading Game argument in alternative chooser and fourth melee argument are observed ABI changes.
// 0x1403BCF90
D2UnitStrc* sub_00000001403BCF90(D2GameStrc* game,D2UnitStrc* unit,int* distance,int* melee){D2UnitStrc* target;int value;if(!sub_00000001403BB480(game,unit,0,1,&target,&value)){SearchArgs arg;arg.first=nullptr;arg.second=nullptr;arg.distance=0x7fffffff;arg.alternative=0x7fffffff;sub_00000001403BC5D0(reinterpret_cast<Game*>(game),reinterpret_cast<Unit*>(unit),&arg,nullptr,5);if(sub_00000001403BB2A0(game,unit,&arg.first,&arg.distance,arg.second,arg.alternative)){target=arg.second;value=arg.alternative;}else{target=arg.first;value=arg.distance;}}if(!target){if(melee)*melee=0;if(distance)*distance=0x7fffffff;return nullptr;}if(melee)*melee=sub_000000014023C6E0(unit,target,0,nullptr);if(distance)*distance=value;return target;}
