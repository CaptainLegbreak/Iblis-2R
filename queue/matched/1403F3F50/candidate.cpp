// Non-original minimal owner/object/path/room prefixes; coordinate helpers use the actual unit-kind2/4/5 path selection.
struct D2GameStrc;struct ObjectData{char p[0x30];unsigned char triggered;};struct D2UnitStrc{int type;char p4[0xc];ObjectData* object;char p18[0x20];void* path;char p40[0xa8];int ownerType,ownerId;char pf0[0x38];unsigned flagsEx;};struct DrlgRoom{char p[0x50];unsigned flags;};struct D2ActiveRoomStrc{char p[0x18];DrlgRoom* room;};
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs actual submitted definition proves Unit* return and Game/type/id ABI; older void declarations discard it.
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
void sub_00000001403B4430(D2GameStrc*,D2UnitStrc*,D2ActiveRoomStrc*,int,int,int,void*,int,int,int); // 0x00000001403B4430
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
inline unsigned char* Trigger(D2UnitStrc* unit){if(!unit||unit->type!=3||!unit->object)return nullptr;return &unit->object->triggered;}
inline int Y(D2UnitStrc* unit){switch(unit->type){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}
inline int X(D2UnitStrc* unit){switch(unit->type){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
// 0x00000001403F3F50
void sub_00000001403F3F50(D2GameStrc* game,D2UnitStrc* unit,int missile){D2UnitStrc* owner;if(unit){auto trigger=Trigger(unit);if(trigger)*trigger=1;if(unit->flagsEx&0x400)owner=sub_00000001403772D0(game,unit->ownerType,unit->ownerId);else owner=nullptr;}else owner=nullptr;int y=Y(unit);int x=X(unit);auto activeRoom=UNITS_GetRoom(unit);sub_00000001403B4430(game,owner,activeRoom,x,y,missile,nullptr,60,1,0);auto room=UNITS_GetRoom(unit);if(room)room->room->flags&=~0x400000U;}



