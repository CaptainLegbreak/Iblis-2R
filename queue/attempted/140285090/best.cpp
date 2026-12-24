#include "D2Assert.h"
// Complete ItemMods1101 AssignDamagePercent and literal AddValue917/GetItems1703 helpers.
struct Unit{int type,cls;};struct StatList;struct StatRow;
struct Property{int property,layer,min,max;};
struct Items{char p0[0x10F];unsigned char min,max;char p111[2];unsigned char min2,max2;};
StatRow* FindStat(unsigned char,int); // 0x00000001400DD5D0
int Base(StatList*,int,StatRow*); // 0x000000014020BB00
void AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E2F0
// 0x0000000140284100
static __declspec(noinline) void Shift(int nType, unsigned int* pValue)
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

Items* ItemTxt(unsigned char,int); // 0x0000000140214DE0
int Throwable(Unit*); // 0x0000000140228C10
int IsA(Unit*,int); // 0x000000014022CD00
unsigned short Format(Unit*); // 0x000000014022EFB0
int Roll(Unit*,int,int); // 0x0000000140283810
StatList* GetList(Unit*,Unit*,int,int); // 0x0000000140283DB0
void SetBase(unsigned char,Unit*,int); // 0x0000000140283E90
int AddRolled(unsigned char,int,Unit*,Unit*,const Property*,int,int,int,int,int,int); // 0x0000000140284210
int AddValue(unsigned char,int,Unit*,Unit*,int,int,int,int,int,int); // 0x0000000140284430
__forceinline Items*Record(unsigned char v,Unit*u,Unit*i){if(u&&u->type==4)return ItemTxt(v,u?u->cls:-1);return ItemTxt(v,i?i->cls:-1);}
__forceinline int Value(unsigned char v,StatList*l,int stat){auto r=FindStat(v,stat);if(!r)return 0;return Base(l,stat<<16,r);}
__forceinline int AddOne(unsigned char v,int type,Unit*u,Unit*item,int stat,int apply,int state,int flags){int value=1;if(type==1)SetBase(v,item,stat);Shift(stat,reinterpret_cast<unsigned*>(&value));auto list=GetList(u,item,state,flags);D2_ASSERT(list);if(apply)value=-Value(v,list,stat);AddStat(v,list,stat,value,0);return 1;}
// 0x0000000140285090
int ITEMMODS_AssignDamagePercent(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int stat,int apply,int state,int flags,Unit*unusedTarget){
 if(Format(item)>=1){D2_ASSERT(property);const int value=Roll(item,property->min,property->max);auto row=Record(version,unit,item);D2_ASSERT(row);
 unsigned char max8=row->max2;if(max8<=row->max)max8=row->max;const int maximum=max8;
 if(IsA(item,45)&&maximum+value*maximum/100<=maximum){if(row->min)AddOne(version,type,unit,item,22,apply,state,flags);if(row->min2)AddOne(version,type,unit,item,24,apply,state,flags);if(Throwable(item))AddOne(version,type,unit,item,160,apply,state,flags);return stat;}
 AddValue(version,type,unit,item,value,17,apply,1,state,flags);AddValue(version,type,unit,item,value,18,apply,1,state,flags);return stat;
 }
 // Actual complete matched11-slot AddRolled definition retains an ignored last input; canonical caller zero view retained.
 AddRolled(version,type,unit,item,property,17,apply,1,state,flags,0);AddRolled(version,type,unit,item,property,18,apply,1,state,flags,0);return stat;
}
