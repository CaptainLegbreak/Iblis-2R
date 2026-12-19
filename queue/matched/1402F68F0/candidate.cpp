struct Room{int x,y,width,height;};
struct Entry{char pad[12];int index;char tail[8];};
struct State{unsigned low,high;Room rooms[15];Entry* entries;int a[15],b[15];char pad[0x78];int index,id;};
// 0x1402F68F0
int sub_00000001402F68F0(void*,State* s){s->b[s->index]=0;s->a[s->index]=s->b[s->index];int index=s->index;Room& room=s->rooms[index];Room& previous=s->rooms[s->entries[index].index];switch(s->a[index]){case 0:room.x=previous.x;room.y=previous.height+previous.y;break;case 1:room.x=previous.x-room.width;room.y=previous.y;break;case 2:room.x=previous.width-room.width+previous.x;room.y=previous.y-room.height;break;case 3:room.x=previous.width+previous.x;room.y=previous.height-room.height+previous.y;break;}return 1;}
