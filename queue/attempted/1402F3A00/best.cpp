#include "D2Assert.h"
#include <string.h>
using U64=unsigned long long;
struct Preset{char prefix[0x24];int sizeX,sizeY;char tail[0x180];};static_assert(sizeof(Preset)==0x1ac,"native preset stride");
struct D2DataTablesStrc;struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
struct PresetTables{char prefix[0x14d8];Preset*records;U64 count;};
inline Preset*GetPreset(unsigned char version,int id){D2_ASSERT(version>=1&&version<=3);if(id>=0){auto t=reinterpret_cast<PresetTables*>(g_aDataTables[version].pDataTables);if((U64)id<t->count)return &t->records[id];}return nullptr;}
struct Cell{unsigned flags,unused;};struct Grid{int width,height;char gap8[8];Cell*cells;int*rows;};struct Outdoors{char prefix[0x60];Grid grid;};struct Level{char prefix[0x18];Outdoors*outdoors;};
inline bool Inside(Grid*g,int x,int y){return x>=0&&x<g->width&&y>=0&&y<g->height;}
inline U64 Packed(Grid*g,int x,int y){return g->cells[(long long)g->rows[y]+x].flags;}
// non-original unsigned value model for the observed low-DWORD flags; stored cell stride remains8B.
struct PackedInfo{U64 value;PackedInfo(unsigned raw):value(raw){}};inline bool SpawnValid(Grid*g,int x,int y){PackedInfo info((unsigned)Packed(g,x,y));return !(info.value&0x1b81ull);}
// Source family D2MOO DrlgOutdoors.cpp TestOutdoorLevelPreset00674230 with versioned preset table and D2R8B cells.
// 0x1402F3A00
bool sub_00000001402F3A00(unsigned char version,Level*level,int x,int y,int presetId,int offset,int flags){int sizeX,sizeY;if(!presetId){sizeX=1;sizeY=1;}else{auto p=GetPreset(version,presetId);sizeX=p->sizeX/8;sizeY=p->sizeY/8;}if(offset){if(flags&1){y-=offset;sizeY+=offset;}if(flags&2)sizeX+=offset;if(flags&4)sizeY+=offset;if(flags&8){x-=offset;sizeX+=offset;}}int endX=x+sizeX,endY=y+sizeY;if(y<endY){auto g=&level->outdoors->grid;for(int i=y;i<endY;++i){for(int j=x;j<endX;++j){if(!Inside(g,j,i)||!SpawnValid(g,j,i))return false;}}}return true;}
