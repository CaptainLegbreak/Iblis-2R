
## 2r-lanes0709-esk (esk), 2026-12-16 19:55:35

One faithful baseline:196 vs193 bytes. Every operation, argument setup, list update, saved register and epilogue matches; only extra body operation is MOV RCX,RBX immediately before failure cleanup2C9AF0. Original omits it because room-placement callee2EF980 preserves RCX=the new room across call. Correct cleanup arity independently proved by covered callee2C9AF0 reading RCX throughout. Do not omit cleanup argument or claim no-arg cleanup: that would silently depend on volatile register state. Needs real676-byte2EF980 body/IPRA knowledge. Declaring a wrong return type or fake register constraints was not attempted. Other struct layouts align precisely. Source:

```cpp
struct Node_1402C9DD0;
struct Room;struct LevelCoords {char pad00[0x10];int x,y;};
struct Level {char pad00[8];int count;char pad0C[4];Room* first;LevelCoords* coords;};
struct Room {Node_1402C9DD0* links;char pad08[0x40];Room* next;char pad50[0x18];int x,y;char pad70[0x20];Level* level;};
Room* sub_00000001402C98B0(Level*,int); // 0x00000001402C98B0
void sub_00000001402C9AF0(Room*); // 0x00000001402C9AF0
void sub_00000001402C9DD0(Node_1402C9DD0**,char*,int); // 0x00000001402C9DD0
int sub_00000001402EF980(Room*,Room*,int); // 0x00000001402EF980
void sub_00000001402EFF20(Room*); // 0x00000001402EFF20
// 0x00000001402F00D0
Room* sub_00000001402F00D0(Room* source,int direction,int initialize){auto room=sub_00000001402C98B0(source->level,2);auto coords=room->level->coords;room->x=coords->x;room->y=coords->y;if(!sub_00000001402EF980(room,source,direction)){sub_00000001402C9AF0(room);return nullptr;}sub_00000001402C9DD0(&source->links,reinterpret_cast<char*>(room),direction);sub_00000001402C9DD0(&room->links,reinterpret_cast<char*>(source),(direction-2)&3);if(initialize)sub_00000001402EFF20(room);auto level=source->level;room->next=level->first;++level->count;level->first=room;return room;}

```
