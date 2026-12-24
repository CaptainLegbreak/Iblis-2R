// Full primary Preset.cpp1058 InitPresetRoomGrids and1006 MovePresetUnitsToRoom.
typedef unsigned long long U64;
// Non-original geometric value constructor, same four source fields and evaluations.
struct Region {int x,y,width,height;Region(int a,int b,int w,int h):x(a),y(b),width(w),height(h){} };
struct Grid {char prefix[8];int width,height,count;char pad14[4];U64*cells;int*rowOffsets;};
struct PresetUnit {char pad0[8];int x;char padC[4];PresetUnit*next;char pad18[0xC];int y;};
struct File {char pad0[0x1C];int wallLayers,floorLayers;char pad24[4];U64*types[4];U64*walls[4];U64*floors[2];U64*shadow;};
struct Map {char pad0[0x10];File*file;Region coord;char pad28[0x30];PresetUnit*units;};
struct Maze {char pad0[8];Map*map;char pad10[8];Grid walls[4],types[4],floors[2],cell;};
struct Room {char pad0[0x40];Maze*maze;char pad48[0x18];Region coord;char pad70[0x28];PresetUnit*units;};
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_00000001402B9060(Grid*,U64*,Region*,int); // 0x00000001402B9060
void sub_00000001402B8A30(Grid*,U64); // 0x00000001402B8A30
void sub_00000001402B89A0(Grid*,U64); // 0x00000001402B89A0
// iblis: differs same verified 40B grid physical layout as Grid_00000001402B89A0; typed shared Grid view, no body or clobber inference.
inline void ToSubtile(int*x,int*y){*x*=5;*y*=5;}
inline int Inside(Region*c,int x,int y){if(x<c->x)return 0;if(y<c->y)return 0;if(x>=c->width+c->x)return 0;return y<c->height+c->y;}
inline void MoveUnits(Room*room){
    Map*map=room->maze->map;
    Region c=room->coord;
    ToSubtile(&c.x,&c.y);ToSubtile(&c.width,&c.height);
    PresetUnit*unit=map->units;
    const int ox=5*room->coord.x;
    PresetUnit*previous=0;
    const int oy=5*room->coord.y;
    while(unit){
        if(Inside(&c,unit->x,unit->y)){
            unit->x-=ox;unit->y-=oy;
            if(previous)previous->next=unit->next;else map->units=unit->next;
            unit->next=room->units;room->units=unit;
            if(previous)unit=previous->next;else unit=map->units;
        }else{previous=unit;unit=unit->next;}
    }
}
// 0x00000001402A1C40
void sub_00000001402A1C40(Room*room){
    { int i=0;Maze*maze=room->maze;Map*map=maze->map;File*file=map->file;
    Region c(room->coord.x-map->coord.x,room->coord.y-map->coord.y,room->coord.width+1,room->coord.height+1);
    const int stride=map->coord.width+1;
    for(i=0;i<file->wallLayers;++i){sub_00000001402B9060(&maze->walls[i],file->walls[i],&c,stride);sub_00000001402B9060(&maze->types[i],file->types[i],&c,stride);}
    if(file->wallLayers)sub_00000001402B8A30(maze->walls,0x84);
    for(i=1;i<file->wallLayers;++i)sub_00000001402B89A0(&maze->walls[i],static_cast<long long>(i<<18));
    for(i=0;i<file->floorLayers;++i){sub_00000001402B9060(&maze->floors[i],file->floors[i],&c,stride);sub_00000001402B89A0(&maze->floors[i],static_cast<long long>(i<<18));}
    sub_00000001402B9060(&maze->cell,file->shadow,&c,stride);
    for(i=0;i<file->floorLayers;++i)sub_00000001402B8A30(&maze->floors[i],0x84);
    sub_00000001402B8A30(&maze->cell,0x84);
    } MoveUnits(room);
}



