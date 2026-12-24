#include "D2Assert.h"
struct D2UnitStrc{char prefix[0x1BD];unsigned char version;};
struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct Record_140180910{short castOverlay,overlay[4];char remainder[0x3A];};
struct Record_1401B7560{char prefix[0x194];int calc;};
Record_140180910*sub_0000000140180910(unsigned char,int); // 0x0000000140180910
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
StatList*sub_000000014020EC20(D2UnitStrc*,int); // 0x000000014020EC20
// iblis: differs the entry it returns is the stat list of a state, passed on to 0x14020BB00; the unit is the one unit type of this source
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB00(StatList*,int,StatRecord*); // 0x000000014020BB00
int sub_000000014028D240(unsigned char,D2UnitStrc*,int,int,int); // 0x000000014028D240
void sub_00000001400CB260(D2UnitStrc*,int,int); // 0x00000001400CB260
int sub_00000001400C7010(D2UnitStrc*,int); // 0x00000001400C7010
// iblis: differs its owner is this unit
void sub_00000001400CAD10(D2UnitStrc*,int,int,int,int,int,int); // 0x00000001400CAD10
// iblis: differs independently established modern seven-slot overlay API, original eight-slot count obsolete; all current seven preserved.
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline int Stat(unsigned char v,StatList*list,int stat){if(!list)return 0;auto row=sub_00000001400DD5D0(v,stat);if(!row)return 0;return sub_000000014020BB00(list,stat<<16,reinterpret_cast<StatRecord*>(row));}
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
// The second range counts by its overlay id (inferred from the original's registers); the first keeps its index.
// Complete first-party PlrSkills.cpp762..841 StateOverlaySpread, validated table16 and current entire named operation flow.
// 0x000000014018B6A0
void sub_000000014018B6A0(D2UnitStrc*u,int state){auto version=Version(u);auto row=sub_0000000140180910(version,state);if(!row)return;auto list=sub_000000014020EC20(u,state);if(!list)return;
 int select=Stat(version,list,169);int skillId=Stat(version,list,350);int level=Stat(version,list,351);auto skill=sub_0000000140067390(version,skillId);if(!skill)return;int count=sub_000000014028D240(version,u,skill->calc,skillId,level);if(count<=0)return;
 int end=row->overlay[1],start=row->overlay[0];count=D2_MIN(count,end-start+1);select=D2_MIN(select,end-start+1);
 if(start>=0&&end>=start){int index=(select-1)*(end-start+1)/count;for(int i=0;i<end-start+1;++i){if(i!=index)sub_00000001400CB260(u,0,start+i);else if(!sub_00000001400C7010(u,start+i))sub_00000001400CAD10(u,start+i,3,0,0,0,0);}}
 start=row->overlay[2];end=row->overlay[3];if(start>=0&&end>=start){int range=end-start+1;int index=(select-1)*range/count;for(int id=start;id-start<range;++id){if(id-start!=index)sub_00000001400CB260(u,0,id);else if(!sub_00000001400C7010(u,id))sub_00000001400CAD10(u,id,3,0,0,0,0);}}
}
