#include "D2Assert.h"
// Complete ItemMods1210 AssignStatPair, literal primary branches and complete already-exact Shift kernel.
struct Unit{int type,cls;};struct StatList;struct StatRow;
struct Property{int property,layer,min,max;};
struct Items{char p0[0x10F];unsigned char min,max;char p111[2];unsigned char min2,max2;};
StatRow* FindStat(unsigned char,int); // 0x00000001400F94C0
int Base(StatList*,int,StatRow*); // 0x0000000140250EA0
void AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254130
// 0x0000000140256800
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

Items* ItemTxt(unsigned char,int); // 0x000000014025BCE0
int Throwable(Unit*); // 0x000000014026FA00
int IsA(Unit*,int); // 0x0000000140273980
unsigned short Format(Unit*); // 0x0000000140275C80
int Roll(Unit*,int,int); // 0x00000001402CD180
StatList* GetList(Unit*,Unit*,int,int); // 0x00000001402CD720
void SetBase(unsigned char,Unit*,int); // 0x00000001402CD800
int AddRolled(unsigned char,int,Unit*,Unit*,const Property*,int,int,int,int,int,int); // 0x00000001402CDA70
int AddValue(unsigned char,int,Unit*,Unit*,int,int,int,int,int,int); // 0x00000001402CDC90
__forceinline Items*Record(unsigned char v,Unit*u,Unit*i){if(u&&u->type==4)return ItemTxt(v,u?u->cls:-1);return ItemTxt(v,i?i->cls:-1);}
__forceinline int Value(unsigned char v,StatList*l,int stat){auto r=FindStat(v,stat);if(!r)return 0;return Base(l,stat<<16,r);}
__forceinline int Add(unsigned char v,int type,Unit*u,Unit*item,int value,int stat,int apply,int state,int flags){return AddValue(v,type,u,item,value,stat,apply,0,state,flags);}
// 0x00000001402CF270
int ITEMMODS_AssignStatPair(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int stat,int apply,int state,int flags,Unit*unusedTarget){
 int min=property->min;int max=property->max;const int next=stat+1;
 Shift(stat,reinterpret_cast<unsigned*>(&min));Shift(next,reinterpret_cast<unsigned*>(&max));
 if(stat==21){int cls;if(unit&&unit->type==4)cls=unit->cls;else cls=item?item->cls:-1;auto row=ItemTxt(version,cls);
 if(!IsA(item,45)||row->max||!row->max2){Add(version,type,unit,item,min,21,apply,state,flags);Add(version,type,unit,item,max,22,apply,state,flags);}
 if(!IsA(item,45)||row->max2||!row->min){Add(version,type,unit,item,min,23,apply,state,flags);Add(version,type,unit,item,max,24,apply,state,flags);}
 if(Throwable(item)){Add(version,type,unit,item,min,159,apply,state,flags);Add(version,type,unit,item,max,160,apply,state,flags);}
 }else{auto list=GetList(unit,item,state,flags);D2_ASSERT(list);if(apply){min=-Value(version,list,stat);max=-Value(version,list,next);}AddStat(version,list,stat,min,0);AddStat(version,list,next,max,0);if(stat==57)AddStat(version,list,326,1,0);}
 return 1;
}
