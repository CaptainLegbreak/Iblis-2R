struct Room{int x,y,width,height;void Set(unsigned value){switch(value){case 0:width=64;height=160;break;case 1:width=160;height=64;break;}}};
struct Entry{char pad[12];int index;char tail[8];};
struct State{unsigned low,high;Room rooms[15];Entry* entries;int a[15],b[15];char pad[0x78];int index,id;};
// 0x1403032F0
int sub_00000001403032F0(void*,State* s){unsigned long long seed=0x6ac690c5ULL*s->low+s->high;s->low=(unsigned)seed;s->high=(unsigned)(seed>>32);unsigned value=(unsigned)seed&1;s->a[s->index]=value;s->b[s->index]=value;Room& room=s->rooms[s->index];room.Set(value);int other=s->entries[s->index].index;Room& previous=s->rooms[other];room.x=previous.x-room.width;int dy=previous.height-room.height;int y=previous.y-16;room.y=dy+y;return 1;}
