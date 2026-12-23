using U64=unsigned long long;
struct Coord{int x,y,width,height;};struct Preset{int id,picked;void*map;U64 flags;};struct Room;
struct Orth{Room*room;int direction,padC,count,pad14;Coord*box;Orth*next;};
struct Room{Orth*orth;char gap8[0x38];Preset*preset;Room*next;char gap50[0x10];Coord coords;};
struct Level{char prefix[0x10];Room*first;};
Room*sub_00000001402F00D0(Room*,int,int); // 0x1402F00D0
struct Self_1402EFC30;
Self_1402EFC30* sub_00000001402EFC30(Self_1402EFC30* pSelf);   // 0x00000001402EFC30
void sub_00000001402C9AF0(Room*); // 0x1402C9AF0
inline int HasMap(Room*r){return !((r->preset->flags>>1)&1);}
// Complete actual Maze977 CheckIfMayPlaceAdjacentPresetRoom; temporary room result lifetime retained.
inline int MayPlace(Room*r,int direction){if(!HasMap(r))return 0;for(Orth*o=r->orth;o;o=o->next){if(o->direction==direction)return 0;}Room*n=sub_00000001402F00D0(r,direction,0);if(n){((Room*)sub_00000001402EFC30((Self_1402EFC30*)n));}const int result=n!=0;if(n){sub_00000001402C9AF0(n);}return result;}
// Full primary Maze1129/1143/1157 directional sibling, actual Room Coord60.
// 0x1402F1480
Room*sub_00000001402F1480(Level*l){Room*result=0;for(Room*r=l->first;r;r=r->next){if((!result||r->coords.x>result->coords.x)&&MayPlace(r,2)){result=r;}}return result;}


