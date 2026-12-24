#include "D2Assert.h"
struct Unit;struct StatList;struct StatRecord;struct Record_1400DD5D0;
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
// 0x140284430
int sub_0000000140284430(unsigned char version,int type,Unit* owner,Unit* fallback,unsigned amount,int stat,int negate,int force,int state,int flags){if(force||type==1)sub_0000000140283E90(version,fallback,stat);if(!amount)return 0;sub_0000000140284100(stat,&amount);auto list=sub_0000000140283DB0(owner,fallback,state,flags);D2_ASSERT(list);int delta;if(negate)delta=-Value(version,list,stat);else delta=amount;STATLIST_AddStat(version,list,stat,delta,0);return 1;}
