// Full primary DrlgLogic.cpp613 and DrlgRoom.cpp194/375 distance hierarchy.
struct Coord{int x,y,width,height;};
struct Room;struct Rooms{Room**data;unsigned long long count;};
struct Room{char prefix[0x10];Rooms near;char gap20[0x40];Coord coord;char gap70[0x38];void*logical;};
void sub_00000001402E6770(Room*,Room*,int,int); // 0x00000001402E6770
inline int Distance(Coord*a,Coord*b,int maximum,int*x,int*y){if(a->x<b->x)*x=b->x-a->width-a->x;else *x=a->x-b->width-b->x;if(a->y<b->y)*y=b->y-a->height-a->y;else *y=a->y-b->height-b->y;return *x>=maximum||*y>=maximum;}
inline int Far(Coord*a,Coord*b,int maximum){int x;return Distance(a,b,maximum,&x,&maximum);}
// Non-original semantic rectangle-bottom accessor; same two real fields.
inline int Bottom(const Coord*c){int value=c->height;value+=c->y;return value;}
// 0x00000001402E6840
void sub_00000001402E6840(Room*room){auto current=room->near.data;auto end=current+room->near.count;for(;current!=end;++current){auto near=*current;if(near!=room&&near->logical){if(!Far(&room->coord,&near->coord,1)){for(int x=room->coord.x;x<=room->coord.x+room->coord.width;++x){sub_00000001402E6770(room,near,x,room->coord.y);sub_00000001402E6770(room,near,x,Bottom(&room->coord));}for(int y=room->coord.y;y<=Bottom(&room->coord);++y){sub_00000001402E6770(room,near,room->coord.x,y);sub_00000001402E6770(room,near,room->coord.x+room->coord.width,y);}}}}}


