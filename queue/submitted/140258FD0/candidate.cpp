// Full primary D2Common/DRLG/Drlg.cpp867..939. Exact259190 independently proves InitLevel version+Level interface. Three source generation branches and warp-record lookup remain opaque.
struct Seed{unsigned low,high;};struct D2DrlgStrc{char a[0x860];unsigned startSeed;};
struct Room{char a[0x48];Room*next;unsigned flags;char a54[0xC];int x,y,width,height;char a70[0x30];unsigned otherFlags;};
struct D2DrlgLevelStrc{int type;char a4[4];int roomCount;char ac[4];Room*first;char a18[0x1B0];D2DrlgStrc*drlg;char a1d0[0x14];Seed seed;char a1ec[0xC];int id;char a1fc[0xC];int centerX[9],centerY[9];int coordCount;int*presetMaps;};
void Maze(unsigned char,D2DrlgLevelStrc*); // 0x00000001402F2B10
void Preset(unsigned char,D2DrlgLevelStrc*); // 0x00000001402EBAC0
void Outdoor(unsigned char,D2DrlgLevelStrc*); // 0x00000001402F4FB0
struct Data_1402E6240{int n0;};struct Owner_1402E6240;
Data_1402E6240*WarpInfo(unsigned char,Owner_1402E6240*,int); // 0x00000001402E6240
// iblis: differs matched void* firstslot is older opaque dataset-context view; actual byte dataset from independently exact259190 and currentCL/R15B chain retained. Owner pointer is same actualDrlg prefix, data points at real nine-int warp array.
inline void InitSeed(Seed*s,unsigned value){s->low=value;s->high=666;}
inline void Restore(D2DrlgLevelStrc*l){if(l->roomCount&&l->presetMaps){int i=0;for(auto r=l->first;r;r=r->next)if(l->presetMaps[i++])r->otherFlags|=1;}}
inline int WarpDestination(unsigned char v,D2DrlgLevelStrc*l,unsigned char index){auto values=WarpInfo(v,reinterpret_cast<Owner_1402E6240*>(l->drlg),l->id);return reinterpret_cast<const int*>(values)[index];}
inline void WarpCoordinates(D2DrlgLevelStrc*l,unsigned char v){int hasWarp=0;for(auto r=l->first;r;r=r->next){if(r->flags&0x30000)hasWarp=1;if((r->flags&0xFF0)&&!hasWarp){unsigned mask=0x10;unsigned char index=0;for(;mask&0xFF0;mask<<=1,++index)if((r->flags&mask)&&WarpDestination(v,l,index)!=-1){hasWarp=1;break;}}if(hasWarp){hasWarp=0;int*x=&l->centerX[l->coordCount];int*y=&l->centerY[l->coordCount];*x=r->x+r->width/2;*y=r->y+r->height/2;*x*=5;*y*=5;++l->coordCount;}}}
// Actual nine-entry source center arrays D2Drlg.h179; no fabricated extent or initialization.
// 0x0000000140258FD0
void sub_0000000140258FD0(unsigned char v,D2DrlgLevelStrc*l){InitSeed(&l->seed,l->id+l->drlg->startSeed);switch(l->type){case 1:Maze(v,l);break;case 2:Preset(v,l);break;case 3:Outdoor(v,l);break;}Restore(l);WarpCoordinates(l,v);}

// Non-original equivalent iteration-state reset at entry to the completed-warp block, before center publication; same local hasWarp clear once per stored room, no extra reads or side effects.
