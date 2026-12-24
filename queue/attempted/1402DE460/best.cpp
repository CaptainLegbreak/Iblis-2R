#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char version;};
union D2SeedStrc{struct{unsigned low,high;};unsigned long long full;};
struct Tables{char gap[0x258];void*itemCodes;};struct Slot{Tables*t;void*unused;};
extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs equivalent actual16B dataset slot and item-code linker projection.
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
int sub_0000000140761FF0(void*,unsigned); // 0x140761FF0
// iblis: differs equivalent opaque read-only code linker.
int sub_00000001402DDD30(D2GameStrc*,D2SeedStrc*,int,int,int); // 0x1402DDD30
int sub_00000001402DDF90(D2GameStrc*,D2SeedStrc*,int,int,int); // 0x1402DDF90
int sub_00000001402DE1F0(D2GameStrc*,D2SeedStrc*,int,int,int,int); // 0x1402DE1F0
inline unsigned long long Roll(D2SeedStrc*s){auto n=0x6ac690c5ull*s->low+s->high;s->full=n;return n;}
// Complete actual range helper Unknown_004BC500.cpp.
__forceinline int Range(D2SeedStrc*s,int min,int max){if(max<=min)return min;int range=max-min;if((range-1)&range)return (unsigned)Roll(s)%range+min;return (Roll(s)&(range-1))+min;}
// Complete primary Items.cpp555 SelectRandomDropItemId; ordinary selectors opaque.
// 0x1402DE460
int sub_00000001402DE460(D2GameStrc*g,D2SeedStrc*s,int level,int type,int ignoreRarity,int allowBodyParts){
 static int gold=sub_0000000140761FF0(GetTables(g->version)->itemCodes,' dlg');
 D2_ASSERT(gold!=-1);D2_ASSERT(gold!=0);D2_ASSERT(level<=65);
 const int diff=65-level;const int half=level>>1;
 int add=half+10;if(level%2)add+=1;
 const int base=half+diff+5;
 int weapon;int& weaponRef=weapon;weaponRef=base+add;
 const int r=Range(s,0,100);
 if(r<diff)return gold;
 if(r<base)return sub_00000001402DDD30(g,s,level,type,ignoreRarity);
 if(r<weapon)return sub_00000001402DDF90(g,s,level,type,ignoreRarity);
 if(r<100)return sub_00000001402DE1F0(g,s,level,type,ignoreRarity,allowBodyParts);
 D2_ASSERT(false);
}


