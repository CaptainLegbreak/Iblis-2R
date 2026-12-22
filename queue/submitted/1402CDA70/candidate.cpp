#include "D2Assert.h"
struct Seed{unsigned low,high;};struct ItemData{unsigned unknown;Seed seed;};struct Unit{int type;int classId;long long gap8;ItemData* data;};struct StatList;struct StatRecord;struct Record_1400F94C0;
void sub_00000001402CD800(unsigned char,Unit*,int); // 0x1402CD800
// 0x0000000140256800
static __declspec(noinline) void sub_0000000140256800(int nType, unsigned int* pValue)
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
StatList* sub_00000001402CD720(Unit*,Unit*,int,int); // 0x1402CD720
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x140250EA0
void sub_0000000140254130(unsigned char,StatList*,int,int,unsigned short); // 0x140254130
inline int Value(unsigned char version,StatList* list,int stat){auto record=sub_00000001400F94C0(version,stat);if(!record)return 0;return sub_0000000140250EA0(list,stat<<16,reinterpret_cast<StatRecord*>(record));}
unsigned short sub_0000000140275C80(Unit*); // 0x0000000140275C80
int sub_00000001402CD180(Unit* item,int min,int max); // 0x00000001402CD180
struct Property_1402CDA70{int property,parameter,min,max;};
inline Seed* GetItemSeed(Unit* item){if(item&&item->type==4&&item->data)return &item->data->seed;return nullptr;}
inline unsigned long long Roll(Seed* s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->high=unsigned(value>>32);s->low=unsigned(value);return value;}
inline unsigned Limited(Seed* s,int max){if(max<=0)return 0;if(max&(max-1))return unsigned(Roll(s))%max;return unsigned(Roll(s))&(max-1);}
// The verified roll 0x1402CD180, inlined here for the forced case.
inline int RollRange(Unit* item,int min,int max){if(min==max)return min;if(min>max){int temp=max;max=min;min=temp;}int count;if(sub_0000000140275C80(item)<1)count=max-min;else count=max-min+1;return min+Limited(GetItemSeed(item),count);}
// Rolls a property's value for an item and adds it to the owner's stat list; negated properties take the list's value off.
// 0x00000001402CDA70
int sub_00000001402CDA70(unsigned char version,int type,Unit* owner,Unit* item,const Property_1402CDA70* property,int stat,int negate,int force,int state,int flags,int unused)
{
    int amount;
    if(force)amount=RollRange(item,property->min,property->max);else amount=sub_00000001402CD180(item,property->min,property->max);
    if(force||type==1)sub_00000001402CD800(version,item,stat);
    if(!amount)return 0;
    sub_0000000140256800(stat,reinterpret_cast<unsigned*>(&amount));
    auto list=sub_00000001402CD720(owner,item,state,flags);
    D2_ASSERT(list);
    int delta;
    if(negate)delta=-Value(version,list,stat);else delta=amount;
    sub_0000000140254130(version,list,stat,delta,0);
    if(stat==58)sub_0000000140254130(version,list,326,1,0);
    return 1;
}
