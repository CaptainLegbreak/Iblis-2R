struct Room_1402AB0A0;
struct Unit {int type;};
struct DynamicPath {unsigned short pad00,x,pad04,y;char pad08[0x18];Room_1402AB0A0* room;char pad28[0x18];Unit* unit;char pad48[0x10];int unitSize,pattern,footprintMask;};
void sub_00000001402AC680(Room_1402AB0A0*,int,int,int,int); // 0x00000001402AC680
void sub_00000001402AC750(Room_1402AB0A0*,int,int,int,int); // 0x00000001402AC750
void sub_00000001402AC3F0(Room_1402AB0A0*,int,int,int,int); // 0x00000001402AC3F0
void sub_00000001402AC4B0(Room_1402AB0A0*,int,int,int,int); // 0x00000001402AC4B0
// PATH_SetFootprintCollisionMask, Codex00648C30, D2MOO Path.cpp.
// 0x000000014026CC80
void sub_000000014026CC80(DynamicPath* path,int mask){auto room=path->room;int x=path->x,y=path->y;if(room){int oldMask=path->footprintMask;if(path->unit&&path->unit->type==3)sub_00000001402AC680(room,x,y,path->unitSize,oldMask);else sub_00000001402AC750(room,x,y,path->pattern,oldMask);}path->footprintMask=mask;if(path->room){if(path->unit&&path->unit->type==3)sub_00000001402AC3F0(path->room,x,y,path->unitSize,mask);else sub_00000001402AC4B0(path->room,x,y,path->pattern,mask);}}
