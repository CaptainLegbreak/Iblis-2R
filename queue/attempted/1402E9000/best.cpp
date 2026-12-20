#include "D2Assert.h"
typedef unsigned long long U64;
struct _RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct sub_0000000140BC7BB0_Object;
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
extern sub_0000000140BC7BB0_Object g_0000000141E15610; // 0x0000000141E15610
extern _RTL_SRWLOCK g_0000000141E156A8; // 0x0000000141E156A8
struct Record{int kind,x,y;};struct Object{unsigned count;Record*data;};
Object* sub_00000001402E8F30(const Object*); // 0x00000001402E8F30
struct Preset{int mode,index,x;int unusedC;Preset*next;Object*ai;int type,y;unsigned spawned;int unused2C;};
struct File{char prefix[0x98];Preset*first;};
struct Map{char prefix[0x10];File*file;int x,y;char gap20[0x38];Preset*first;};
struct Seed{unsigned low,high;};
struct Tables{char prefix[0xF98];int monCount;char gapF9C[0x11C];int superCount;};
struct Slot{Tables*data;void*unused;};extern Slot g_0000000141E14C40[]; // 0x0000000141E14C40
inline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_0000000141E14C40[v].data;}
// Modern GetMonsterId retains the observed signed-short result, including -1.
inline int MonsterId(int id,int count){return static_cast<short>(id>=0&&id<count?id:-1);}
// Game seed arithmetic, full source SEED_RollRandomNumber; callers use low DWORD explicitly.
inline U64 Random(Seed*s){U64 result=0x6AC690C5ull*s->low+s->high;s->low=static_cast<unsigned>(result);s->high=static_cast<unsigned>(result>>32);return result;}
__forceinline Preset* Copy(Preset*src,int x,int y){AcquireSRWLockExclusive(&g_0000000141E156A8);auto dst=static_cast<Preset*>(sub_0000000140BC8000(&g_0000000141E15610));ReleaseSRWLockExclusive(&g_0000000141E156A8);*dst={};dst->type=src->type;dst->index=src->index;dst->mode=src->mode;dst->x=x+src->x;dst->y=y+src->y;dst->spawned=src->spawned;if(src->ai){dst->ai=sub_00000001402E8F30(src->ai);for(unsigned i=0;i<dst->ai->count;++i){dst->ai->data[i].x+=x;dst->ai->data[i].y+=y;}}return dst;}
// Complete primary Preset.cpp1847 AddPresetUnitToDrlgMap, source-local modern dataset/table widths.
// 0x00000001402E9000
void sub_00000001402E9000(unsigned char version,Map*map,Seed*seed){auto unit=map->file->first;int x=map->x,y=map->y;x*=5;y*=5;for(;unit;unit=unit->next){switch(unit->type){case 1:{int monCount=GetTables(version)->monCount;if(unit->index<monCount){switch(MonsterId(unit->index,monCount)){case 204:case 205:case 371:case 372:if(static_cast<unsigned>(Random(seed))%3)continue;break;}}else if(unit->index-monCount>=GetTables(version)->superCount){const int count=GetTables(version)->monCount;switch(unit->index-count-GetTables(version)->superCount){case 33:if(!(Random(seed)&3))continue;break;case 34:if(!(Random(seed)&1))continue;break;case 35:if(Random(seed)&3)continue;break;}}break;}case 2:switch(unit->index){case 196:case 261:if(Random(seed)&1)continue;break;case 581:if(!(Random(seed)&3))continue;break;}break;}auto fresh=Copy(unit,x,y);fresh->next=map->first;map->first=fresh;}}


