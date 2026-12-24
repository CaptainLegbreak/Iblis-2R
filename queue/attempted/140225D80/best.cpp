struct Room_140263330;
struct Unit {int type;};
struct DynamicPath {unsigned short pad00,x,pad04,y;char pad08[0x18];Room_140263330* room;char pad28[0x18];Unit* unit;char pad48[0x10];int unitSize,pattern,footprintMask;};
void sub_0000000140264910(Room_140263330*,int,int,int,int); // 0x0000000140264910
void sub_00000001402649E0(Room_140263330*,int,int,int,int); // 0x00000001402649E0
void sub_0000000140264680(Room_140263330*,int,int,int,int); // 0x0000000140264680
void sub_0000000140264740(Room_140263330*,int,int,int,int); // 0x0000000140264740
// PATH_SetFootprintCollisionMask, Codex00648C30, D2MOO Path.cpp.
// 0x0000000140225D80
void sub_0000000140225D80(DynamicPath* path,int mask){auto room=path->room;int x=path->x,y=path->y;if(room){int oldMask=path->footprintMask;if(path->unit&&path->unit->type==3)sub_0000000140264910(room,x,y,path->unitSize,oldMask);else sub_00000001402649E0(room,x,y,path->pattern,oldMask);}path->footprintMask=mask;if(path->room){if(path->unit&&path->unit->type==3)sub_0000000140264680(path->room,x,y,path->unitSize,mask);else sub_0000000140264740(path->room,x,y,path->pattern,mask);}}
