// Complete primary RoomTile.cpp973 LoadInitRoomTile, with inline Floor/Shadow initialization.
typedef unsigned long long U64;
struct Cache;
struct Tile {int screenX,screenY,x,y;char pad10[8];unsigned flags;char pad1C[4];Cache*cache;int type;char pad2C[4];Tile*next;unsigned popFlags;unsigned char red,green,blue;char unknown3F[9];};
// Full72B stride independently proven by matched2EC080 Entry72 allocation/copy, unknown tail never accessed.
struct Tiles {char pad0[0x14];int floors,roofs;char pad1C[0x24];Tile*floorData;char pad48[0x18];Tile*roofData;};
struct Level {char pad0[0x1F8];int id;};
struct Room {char pad0[0x60];int x,y,width,height;char pad70[0x18];Tiles*tiles;Level*level;};
Cache* sub_00000001402F9CB0(Room*,int,U64); // 0x00000001402F9CB0
void sub_00000001402F9E60(unsigned char,Room*,Tile*,U64,int,int,int); // 0x00000001402F9E60
// iblis: differs full known AddTilePresetUnits role and owncaller establish true leading datasetbyte, same7slots as void*/void*/Stats* legacy opaque view.
void sub_00000001402FA0C0(unsigned char,Room*,Tile*,U64,int,int,int); // 0x00000001402FA0C0
// iblis: differs true datasetbyte and physical Tile72 prefix independently established by matched2FA360 and complete primary; all7slots and discarded result retained.
int sub_00000001402FA360(unsigned char,Room*,Tile*,int,int,U64,Cache*); // 0x00000001402FA360
// iblis: differs actual U64 packed flags parameter rather than old opaque void* view, proved entire current caller; same7physicalslots and int result retained/discarded.
Tile* sub_00000001402FA1F0(unsigned char,Room*,Tile**,int,int,U64,Cache*,int); // 0x00000001402FA1F0
void sub_00000001402FA580(unsigned char,Room*,int,int,U64,int); // 0x00000001402FA580
void sub_00000001402FA7F0(unsigned char,Room*,int,int,U64,int); // 0x00000001402FA7F0
void sub_00000001402FA650(unsigned char,Room*,Tile*,U64,int); // 0x00000001402FA650
void sub_00000001402FAED0(unsigned char,Room*,int,U64,int,int); // 0x00000001402FAED0
__forceinline int Inside(Room*r,int x,int y){if(x<r->x)return false;if(y<r->y)return false;if(x>=r->width+r->x)return false;return y<r->height+r->y;}
__forceinline Tile* Floor(unsigned char v,Room*r,Tile**output,int x,int y,U64 flags,Cache*c){auto grid=r->tiles;Tile*t=&grid->floorData[grid->floors];if(output){t->next=*output;*output=t;}else t->next=0;++grid->floors;sub_00000001402FA360(v,r,t,x,y,flags,c);return t;}
__forceinline Tile* Shadow(unsigned char v,Room*r,Tile**output,int x,int y,U64 flags,Cache*c){auto grid=r->tiles;Tile*t=&grid->roofData[grid->roofs];if(output){t->next=*output;*output=t;}else t->next=0;++grid->roofs;
    t->x=x-r->x;t->y=y-r->y;int nextY=y+1;t->screenX=80*(x-nextY);t->screenY=(80*(nextY+x)>>1)+40;
    t->cache=c;t->type=13;t->flags=0;t->popFlags=0;t->green=0xFF;t->blue=0xFF;t->red=0xFF;
    sub_00000001402FA0C0(v,r,t,flags,13,x,y);return t;
}
// 0x00000001402FB090
void sub_00000001402FB090(unsigned char version,Room*room,U64 packed,int type,int x,int y,int fill){
    const unsigned char style=static_cast<unsigned char>((packed>>20)&0x3F);
    const unsigned char sequence=static_cast<unsigned char>(packed>>8);
    if((type==11||type==10)&&style>=8)return;
    // Labelled signed DWORD mask view: modern packed64 native sign-extends the legacy bit31 literal.
    if(type==0&&style==30&&(sequence==0||sequence==1))packed|=static_cast<U64>(-0x80000000ll);
    const bool hidden=(packed&static_cast<U64>(-0x80000000ll))!=0;
    if(hidden){switch(type){
        case 10:case 11:if(style<8){sub_00000001402FA580(version,room,x,y,packed,type);sub_00000001402FA7F0(version,room,x,y,packed,type);}return;
        case 8:case 9:switch(room->level->id){case 111:case 112:case 117:break;default:sub_00000001402F9E60(version,room,0,packed,x,y,type);return;}break;
        default:break;
    }}
    if(packed&4){
        if(packed&2){if(style==30&&(sequence==0||sequence==1))packed&=~U64(0x80);sub_00000001402FAED0(version,room,0,packed,x,y);return;}
        if(packed&1){sub_00000001402FAED0(version,room,type,packed,x,y);return;}
        if((packed&0x8000000)&&!hidden){sub_00000001402FAED0(version,room,13,packed,x,y);return;}
    }
    if(packed&2){Floor(version,room,0,x,y,packed,sub_00000001402F9CB0(room,0,packed));}
    else if(fill&&Inside(room,x,y)){
        // Actual blank tile rebuilding narrows the packed DWORD before adding bit31.
        U64 blank=static_cast<unsigned>(packed)&0x7FFFFF7Fu;blank|=0x80000000u;
        Cache*c;if(room->level->id!=74)c=sub_00000001402F9CB0(room,0,0x1E00000);else c=sub_00000001402F9CB0(room,0,0x1E00100);
        Floor(version,room,0,x,y,blank,c);
    }
    if(packed&1){Cache*c=sub_00000001402F9CB0(room,type,packed);Tile*t=sub_00000001402FA1F0(version,room,0,x,y,packed,c,type);if((type==11||type==10)&&room->level->id!=133)sub_00000001402FA650(version,room,t,packed,type);}
    if(packed&0x8000000)Shadow(version,room,0,x,y,packed,sub_00000001402F9CB0(room,13,packed));
}



