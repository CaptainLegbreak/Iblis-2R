struct Coordinates{int x,y,width,height;};
struct D2DrlgRoomStrc{char gap0[0x10];D2DrlgRoomStrc**near;unsigned long long nearCount;char gap20[0x28];D2DrlgRoomStrc*next;char gap50[0x10];Coordinates coordinates;};
struct D2DrlgLevelStrc{char gap0[0x10];D2DrlgRoomStrc*first;char gap18[0xC];Coordinates coordinates;char gap34[0x184];D2DrlgLevelStrc*next;char gap1C0[0x38];int id;};
struct D2DrlgStrc{char gap0[0x868];D2DrlgLevelStrc*levels;};
D2DrlgLevelStrc*sub_0000000140258560(unsigned char,D2DrlgStrc*,int); // 0x140258560
// iblis: differs fullprimaryDrlg1053/AllocLevel role and owncurrentcall establish actualversionbyteECX,drlgRDX,levelIdR8 andLevel*return; olderItem*/void*/Owner* declarations are unnamedopaqueviews. No callee implementation or clobber claim.
void sub_0000000140258FD0(unsigned char,D2DrlgLevelStrc*); // 0x140258FD0
// Complete primaryInlineGetLevel/InitLevel role fromDrlg1053/1325 andactualcurrentowncallflow. All actual dataset-prefixed slots retained; implementationsopaque.
inline int Inside(Coordinates*c,int x,int y){if(x<c->x)return 0;if(y<c->y)return 0;if(x>=c->width+c->x)return 0;return y<c->height+c->y;}
inline int LevelId(D2DrlgStrc*d,int x,int y){for(auto level=d->levels;level;level=level->next)if(Inside(&level->coordinates,x,y))return level->id;return 0;}
inline D2DrlgLevelStrc*GetLevel(unsigned char version,D2DrlgStrc*d,int id){for(auto level=d->levels;level;level=level->next)if(level->id==id)return level;return sub_0000000140258560(version,d,id);}
inline D2DrlgRoomStrc*Find(D2DrlgLevelStrc*level,int x,int y){for(auto room=level->first;room;room=room->next)if(Inside(&room->coordinates,x,y))return room;return nullptr;}
// FullprimaryDrlg1325 +1024/1053/1104 andDrlgRoom427. Independentexact378B50 proves actualsixslots version,x,y,Drlg,RoomHint,Level. ModernnearCount is64bit andthe finalroomscan has no retailassert sites; source-known oldfile-line debugasserts notintroduced. Existingalloc/init opaque, onlyown-targetlocalgeometry/listlogic.
// 0x140259190
D2DrlgRoomStrc*sub_0000000140259190(unsigned char version,int x,int y,D2DrlgStrc*d,D2DrlgRoomStrc*hint,D2DrlgLevelStrc*level){if(hint){if(Inside(&hint->coordinates,x,y))return hint;for(unsigned long long i=0;i<hint->nearCount;++i){auto near=hint->near[i];if(hint!=near&&Inside(&near->coordinates,x,y))return near;}}if(!level)level=GetLevel(version,d,LevelId(d,x,y));if(!level->first)sub_0000000140258FD0(version,level);return Find(level,x,y);}

