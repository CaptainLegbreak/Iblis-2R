// Complete primary OutDesr.cpp466 PlacePair + packed-grid/validity helpers Outdoors_00674040.cpp98..107. ExactRiver/Columns caller establishes dataset,Level,column.
using U64=unsigned long long;using S64=long long;
struct Seed{unsigned low,high;};
struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};
struct Outdoor{unsigned flags;Grid grids[4];int width,count,gridWidth,gridHeight;};
struct Level{char p[0x18];Outdoor*out;char q[0x1C4];Seed seed;};
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs complete primary/current whole call prove seven physical inputs including dataset/Level,x,y,preset,picked,bool; older address-only callback view has onlythree. Allsource-used inputs retained.
__forceinline unsigned Random(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=unsigned(n>>32);s->low=unsigned(n);return unsigned(n);}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
__forceinline U64 Cell(Grid*g,int x,int y){return g->cells[S64(g->rows[y])+x];}
__forceinline int PackedInfo(Outdoor*out,int x,int y){return int(Cell(&out->grids[2],x,y));}
__forceinline int Valid(Level*l,int x,int y){return !(PackedInfo(l->out,x,y)&0x1B81);}
// 0x0000000140304700
void sub_0000000140304700(unsigned char version,Level*level,int column){
 Outdoor*out=level->out;const int bridge=out->flags&4;const int range=out->gridHeight-2;const int rand=Limited(&level->seed,range);
 for(int i=0;i<range;++i){
 const int y=(rand+i)%range+1;
 if(bridge){if(!Valid(level,column-1,y))continue;}else{if(!Valid(level,column-1,y))continue;if(!Valid(level,column+2,y))continue;}
 if((Cell(&out->grids[2],column,y)&0xF0000)==0x30000&&(Cell(&out->grids[2],column+1,y)&0xF0000)==0x30000){
 sub_00000001402F3BA0(version,level,column,y,28,1,false);
 sub_00000001402F3BA0(version,level,column+1,y,28,bridge?3:2,false);return;
 }
 }
}
