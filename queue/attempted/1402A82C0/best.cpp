struct Node_1402808F0;
struct Room;struct LevelCoords {char pad00[0x10];int x,y;};
struct Level {char pad00[8];int count;char pad0C[4];Room* first;LevelCoords* coords;};
struct Room {Node_1402808F0* links;char pad08[0x40];Room* next;char pad50[0x18];int x,y;char pad70[0x20];Level* level;};
Room* sub_00000001402803D0(Level*,int); // 0x00000001402803D0
void sub_0000000140280610(Room*); // 0x0000000140280610
void sub_00000001402808F0(Node_1402808F0**,char*,int); // 0x00000001402808F0
int sub_00000001402A7B70(Room*,Room*,int); // 0x00000001402A7B70
void sub_00000001402A8110(Room*); // 0x00000001402A8110
// 0x00000001402A82C0
Room* sub_00000001402A82C0(Room* source,int direction,int initialize){auto room=sub_00000001402803D0(source->level,2);auto coords=room->level->coords;room->x=coords->x;room->y=coords->y;if(!sub_00000001402A7B70(room,source,direction)){sub_0000000140280610(room);return nullptr;}sub_00000001402808F0(&source->links,reinterpret_cast<char*>(room),direction);sub_00000001402808F0(&room->links,reinterpret_cast<char*>(source),(direction-2)&3);if(initialize)sub_00000001402A8110(room);auto level=source->level;room->next=level->first;++level->count;level->first=room;return room;}
