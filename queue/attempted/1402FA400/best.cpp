// Non-original partial tile record, room and allocation-buffer models.
struct Base{char pad[6];unsigned short flags;};
struct Stats{int x,y,relativeX,relativeY;char p[8];unsigned flags;char p2[4];Base* base;int mode;char p3[4];Stats* next;unsigned unknown;unsigned char variant;unsigned char shade;unsigned char shade2;char tail[9];};
struct Buffer{char pad[0x18];int count;char p[0x44];Stats* tiles;};
struct Room{char pad[0x60];int x,y;char p[0x20];Buffer* buffer;};
// Same stat-list ABI viewed through the tile record's observed shared prefix.
void sub_00000001402FA0C0(unsigned char,void*,Stats*,unsigned long long,int,int,int); // 0x00000001402FA0C0
// iblis: differs caller proves byte-valued version in ECX rather than earlier opaque pointer view.
// 0x00000001402FA400
Stats* sub_00000001402FA400(unsigned char version,Room* room,Stats** chain,int x,int y,unsigned long long flags,Base* base){auto buffer=room->buffer;auto result=&buffer->tiles[buffer->count];if(chain){result->next=*chain;*chain=result;}else result->next=nullptr;++buffer->count;result->relativeX=x-room->x;result->relativeY=y-room->y;int row=y+1;result->mode=13;result->flags=0;result->unknown=0;result->shade=0xff;result->shade2=0xff;result->x=80*(x-row);result->y=(80*(row+x)>>1)+40;result->base=base;result->variant=0xff;sub_00000001402FA0C0(version,room,result,flags,13,x,y);return result;}
