struct Record1402A06A0{char pad[0x24];int x,y;};
Record1402A06A0* sub_00000001402A06A0(unsigned char,int); // 0x1402A06A0
struct Room{int x,y,width,height;void Set(unsigned value){switch(value){case 0:width=64;height=160;break;case 1:width=160;height=64;break;}}};
struct State{unsigned low,high;Room rooms[15];char reserved[8];int a[15],b[15];char pad[0x78];int index,id;};
// 0x1403033B0
int sub_00000001403033B0(unsigned char version,State* s){unsigned long long seed=0x6ac690c5ULL*s->low+s->high;s->low=(unsigned)seed;s->high=(unsigned)(seed>>32);unsigned value=(unsigned)seed&1;s->a[s->index]=value;s->b[s->index]=value;s->rooms[s->index].Set(value);auto record=sub_00000001402A06A0(version,s->id);s->rooms[s->index].x=record->x;s->rooms[s->index].y=record->y;return 1;}
