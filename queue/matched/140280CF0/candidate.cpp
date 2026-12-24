#include "D2Assert.h"
// Complete primary DrlgRoom.cpp760 LinkRoomToWarpDestination +Drlg1294 GetLevel.
struct Room;
struct Drlg;
struct D2DrlgLevelStrc {char pad0[0x10];Room*first;char pad18[0x1A0];D2DrlgLevelStrc*next;char pad1C0[8];Drlg*drlg;char pad1D0[0x28];int id;};
struct Drlg {char pad0[0x868];D2DrlgLevelStrc*levels;};
struct Room {char pad0[0x90];D2DrlgLevelStrc*level;};
struct Data_140281190 {int values[8];};
struct Data_14029E430 {int warp[8];};
Data_140281190* sub_0000000140281190(unsigned char,Drlg*,int); // 0x0000000140281190
// iblis: differs true datasetbyte andsameopaqueDrlg owner prefix from full primary+independentlyknown current caller, threephysicalinputs retained.
Data_14029E430* sub_000000014029E430(unsigned char,Drlg*,int); // 0x000000014029E430
// iblis: differs same truebyte/Drlg view independentlyvalidated own402 WallWarp; returneddata is WarpArray prefix, all3inputs.
D2DrlgLevelStrc* sub_0000000140211B60(unsigned char,Drlg*,int); // 0x0000000140211B60
// iblis: differs actual three-input AllocateLevel role/typedreturn independentlyverified own259190; olderunnamedItem/contextviews represent same physical slots.
void sub_0000000140212120(unsigned char,D2DrlgLevelStrc*); // 0x0000000140212120
int sub_0000000140280B80(unsigned char version,Room*a,unsigned char id,Room*b,unsigned char flag,int direction);   // 0x0000000140280B80
inline D2DrlgLevelStrc*GetLevel(unsigned char v,Drlg*d,int id){for(D2DrlgLevelStrc*l=d->levels;l;l=l->next)if(l->id==id)return l;return sub_0000000140211B60(v,d,id);}
inline int WarpDestination(unsigned char v,D2DrlgLevelStrc*l,unsigned char id){return sub_000000014029E430(v,l->drlg,l->id)->warp[id];}
// 0x0000000140280CF0
void sub_0000000140280CF0(unsigned char version,Room*room,unsigned char warp){
    D2_ASSERT(room&&warp<8);
    D2DrlgLevelStrc*level=room->level;int levelId=level->id;
    int*source=sub_0000000140281190(version,level->drlg,levelId)->values;
    int destinationId=source[warp];
    D2DrlgLevelStrc*destination=GetLevel(version,level->drlg,destinationId);
    int*target=sub_0000000140281190(version,level->drlg,destinationId)->values;
    int direction=WarpDestination(version,level,warp);
    if(!destination->first)sub_0000000140212120(version,destination);
    int linked=0;
    if(direction!=-1){
        int sourceCount=0,targetCount=0;
        for(unsigned char i=0;i<warp;++i)if(source[i]==destinationId)++sourceCount;
        for(unsigned char i=0;i<8;++i){if(target[i]==levelId){if(sourceCount==targetCount){if(sub_0000000140280B80(version, room, warp, destination->first, static_cast<char>(i), direction))linked=1;break;}++targetCount;}}
    }
    if(!linked){for(unsigned char i=0;i<8;++i){if(target[i]==levelId&&sub_0000000140280B80(version, room, warp, destination->first, static_cast<char>(i), direction))break;}}
}
