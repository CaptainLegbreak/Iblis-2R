#include "D2Assert.h"
struct Seed{unsigned low,high;};
struct ItemData{int quality;Seed seed;char pC[0x38-0xC];int level;};
struct D2UnitStrc{int type;char p4[0xC];ItemData*data;char p18[0x1BD-0x18];unsigned char version;};
struct Affix{char p0[0x22];unsigned short version;char p24[0x54-0x24];unsigned char spawnable;char p55[3];int level;char p5C[0x8C-0x5C];};
static_assert(sizeof(Affix)==0x8C,"Affix");
struct AffixTable{Affix*all;char p8[0x10];Affix*suffix;Affix*prefix;Affix*automatic;};
struct Tables{char p0[0x1608];AffixTable affixes;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
unsigned short sub_0000000140275C80(D2UnitStrc*); // 0x0000000140275C80
int sub_00000001402D0B90(D2UnitStrc*,const Affix*); // 0x00000001402D0B90
void sub_00000001402D0040(int,D2UnitStrc*,D2UnitStrc*,const void*,int); // 0x00000001402D0040
// Modern five-input AssignProperty independently implemented in exact3184B0; old applyType is absent. No private callee body or clobber model.
struct Entry{int index;Affix*affix;};
inline AffixTable*GetTable(D2UnitStrc*u){D2_ASSERT(u&&u->version>=1&&u->version<=3);return &g_aDataTables[u->version].tables->affixes;}
inline Seed*GetSeed(D2UnitStrc*u){if(u->type==4&&u->data)return &u->data->seed;return nullptr;}
inline unsigned Roll(Seed*s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return(unsigned)value;}
inline int ItemLevel(D2UnitStrc*u){if(u->type==4&&u->data){if(u->data->level<1)u->data->level=1;return u->data->level;}return 1;}
inline int Limited(Seed*s,int maximum){if(maximum<=0)return 0;unsigned long long value=s->high+0x6AC690C5ull*s->low;unsigned result;if((maximum-1)&maximum)result=(unsigned)value%maximum;else result=(unsigned)value&(maximum-1);s->high=(unsigned)(value>>32);s->low=(unsigned)value;return(int)result;}
// Complete ItemsMagic.cpp516 bounded legacy affix selection; current 140-byte row, table prefix and modern five-slot opaque property API.
// 0x00000001403CAD80
short sub_00000001403CAD80(D2UnitStrc*item,int requireSpawnable,int forceRoll,int assign,int prefix,int preferred){
 Entry choices[512];AffixTable*table=GetTable(item);if(!table)return 0;
 Affix*record;long long count;if(prefix){record=table->prefix;count=table->automatic-record;}else{record=table->suffix;count=table->prefix-record;}if(!record)return 0;
 const long long first=record-table->all;int index=-1;int maximum=0;
 const unsigned roll=Roll(GetSeed(item));const unsigned short format=sub_0000000140275C80(item);
 if((roll&1)||forceRoll){int level=ItemLevel(item)+2;level=level>1?level:1;level=level<99?level:99;
 for(long long i=0;i<count;++i){if((!requireSpawnable||record[i].spawnable)&&(record[i].version<100||format>=100)&&record[i].level<=level&&sub_00000001402D0B90(item,&record[i])&&maximum<511){choices[maximum].affix=&record[i];choices[maximum].index=(int)(first+i);++maximum;}}
 if(maximum<=0)return 0;int random=Limited(GetSeed(item),maximum);if(random>=maximum)return 0;Entry*selected=&choices[random];if(!selected)return 0;index=selected->index;
 if(preferred>0){preferred+=(int)first;if(preferred>0){for(int i=0;i<maximum;++i){Entry*current=&choices[i];if(current->index==preferred-1){index=current->index;selected=current;goto Apply;}}index=-1;}}
 Apply:if(assign)sub_00000001402D0040(0,nullptr,item,selected->affix,0);
 }return(short)(index+1);
}
