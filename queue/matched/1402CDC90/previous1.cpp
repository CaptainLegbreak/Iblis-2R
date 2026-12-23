#include "D2Assert.h"
struct Unit;struct StatList;struct StatRecord;struct Record_1400F94C0;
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
// 0x1402CDC90
int sub_00000001402CDC90(unsigned char version,int type,Unit* owner,Unit* fallback,unsigned amount,int stat,int negate,int force,int state,int flags){if(force||type==1)sub_00000001402CD800(version,fallback,stat);if(!amount)return 0;sub_0000000140256800(stat,&amount);auto list=sub_00000001402CD720(owner,fallback,state,flags);D2_ASSERT(list);int delta;if(negate)delta=-Value(version,list,stat);else delta=amount;sub_0000000140254130(version,list,stat,delta,0);return 1;}
