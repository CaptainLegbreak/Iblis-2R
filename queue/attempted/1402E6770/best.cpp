struct D2LogicalSubsetStrc{char pad[0x20];int group;char pad24[4];int id;};struct D2RoomStrc_1402E72C0{char pad[0x60];int x,y,w,h;char pad70[0x20];struct Level*level;};struct Level{char pad[0x1f8];int id;};
D2LogicalSubsetStrc* sub_00000001402E72C0(D2RoomStrc_1402E72C0*,int,int); // 0x00000001402E72C0
void sub_00000001402E66A0(D2RoomStrc_1402E72C0*,int,int,int); // 0x00000001402E66A0
// iblis: differs Same proven room prefix as submitted Room; name follows canonical lookup declaration.
inline bool Contains(D2RoomStrc_1402E72C0*r,int x,int y){return x>=r->x&&y>=r->y&&x<=r->x+r->w&&y<=r->y+r->h;}
// 0x00000001402E6770
void sub_00000001402E6770(D2RoomStrc_1402E72C0*dest,D2RoomStrc_1402E72C0*source,int x,int y){int savedY=y;if(x<source->x||y<source->y||x>source->x+source->w||savedY>source->y+source->h)return;auto a=sub_00000001402E72C0(source,x,savedY);auto b=sub_00000001402E72C0(dest,x,y);if(a->id&&b->id&&source->level->id==dest->level->id&&a->id!=b->id&&a->group==b->group)sub_00000001402E66A0(dest,b->id,a->id,a->group);}
