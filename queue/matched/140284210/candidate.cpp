#include "D2Assert.h"
struct Seed{unsigned low,high;};struct ItemData{unsigned unknown;Seed seed;};struct Unit{int type;int classId;long long gap8;ItemData* data;};struct StatList;struct StatRecord;struct Record_1400DD5D0;
void sub_0000000140283E90(unsigned char,Unit*,int); // 0x140283E90
// 0x0000000140284100
static __declspec(noinline) void sub_0000000140284100(int nType, unsigned int* pValue)
{
    switch (nType)
    {
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 216:
    case 217:
        *pValue <<= 8;
        break;

    case 57:
    case 58:
        return;
    }
}
StatList* sub_0000000140283DB0(Unit*,Unit*,int,int); // 0x140283DB0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int sub_000000014020BB00(StatList*,int,StatRecord*); // 0x14020BB00
void STATLIST_AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x14020E2F0
inline int Value(unsigned char version,StatList* list,int stat){auto record=sub_00000001400DD5D0(version,stat);if(!record)return 0;return sub_000000014020BB00(list,stat<<16,reinterpret_cast<StatRecord*>(record));}
unsigned short sub_000000014022EFB0(Unit*); // 0x000000014022EFB0
int sub_0000000140283810(Unit* item,int min,int max); // 0x0000000140283810
struct Property_140284210{int property,parameter,min,max;};
inline Seed* GetItemSeed(Unit* item){if(item&&item->type==4&&item->data)return &item->data->seed;return nullptr;}
inline unsigned long long Roll(Seed* s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->high=unsigned(value>>32);s->low=unsigned(value);return value;}
inline unsigned Limited(Seed* s,int max){if(max<=0)return 0;if(max&(max-1))return unsigned(Roll(s))%max;return unsigned(Roll(s))&(max-1);}
// The verified roll 0x140283810, inlined here for the forced case.
inline int RollRange(Unit* item,int min,int max){if(min==max)return min;if(min>max){int temp=max;max=min;min=temp;}int count;if(sub_000000014022EFB0(item)<1)count=max-min;else count=max-min+1;return min+Limited(GetItemSeed(item),count);}
// Rolls a property's value for an item and adds it to the owner's stat list; negated properties take the list's value off.
// 0x0000000140284210
int sub_0000000140284210(unsigned char version,int type,Unit* owner,Unit* item,const Property_140284210* property,int stat,int negate,int force,int state,int flags,int unused)
{
    int amount;
    if(force)amount=RollRange(item,property->min,property->max);else amount=sub_0000000140283810(item,property->min,property->max);
    if(force||type==1)sub_0000000140283E90(version,item,stat);
    if(!amount)return 0;
    sub_0000000140284100(stat,reinterpret_cast<unsigned*>(&amount));
    auto list=sub_0000000140283DB0(owner,item,state,flags);
    D2_ASSERT(list);
    int delta;
    if(negate)delta=-Value(version,list,stat);else delta=amount;
    STATLIST_AddStat(version,list,stat,delta,0);
    if(stat==58)STATLIST_AddStat(version,list,326,1,0);
    return 1;
}
