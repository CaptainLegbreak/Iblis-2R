struct Level{char prefix[0x1F8];int id;};struct DrlgRoom{char prefix[0x90];Level*level;};struct D2ActiveRoomStrc{char prefix[0x18];DrlgRoom*drlg;};
struct Unit{unsigned type;char gap4[0x1B9];unsigned char version;};
struct Record_1401B7560{char prefix[0x25];unsigned char flagsTown;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
D2ActiveRoomStrc*UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs same actual Unit identity, opaque canonical room API.
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Town(D2ActiveRoomStrc*r){if(r){switch(r->drlg->level->id){case 1:case 40:case 75:case 103:case 109:return 1;}}return 0;}
int sub_0000000140180A70(Unit*,int*,int*); // 0x140180A70
// iblis: differs same actual Unit identity, full coordinate output API.
D2ActiveRoomStrc*COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x140255D60
// Complete primary ClientSkillsMon1553 CheckTargetRoom2; actual flagsTown byte25.
// 0x1401BCBA0
int sub_00000001401BCBA0(Unit*u,int id,int unused){auto record=sub_0000000140067390(Version(u),id);if(!record)return 0;auto room=UNITS_GetRoom(u);if(!room)return 0;int x,y;if(!sub_0000000140180A70(u,&x,&y))return 0;room=COLLISION_GetRoomBySubTileCoordinates(room,x,y);if(!room)return 0;if(!(record->flagsTown&1)&&Town(room))return 0;return 1;}
