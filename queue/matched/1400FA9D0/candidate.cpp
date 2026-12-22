#include "D2Assert.h"
struct EventData_1400FA9D0 { unsigned char pad[6]; unsigned char type,index,value; };
struct D2UnitStrc;
struct EventArgs_1400CCE90;
int sub_00000001400CCE90(int nEvent, D2UnitStrc* pUnit, EventArgs_1400CCE90* pArgs, int nValue, int nAltValue);   // 0x00000001400CCE90
// 0x00000001400FA9D0
void sub_00000001400FA9D0(void* context,const EventData_1400FA9D0* event)
{
 D2_ASSERT(context);
 struct Data { int nIndex,nUnused; unsigned long long nValue; int tail[10]; } data;
 data.nIndex=event->index; data.nUnused=0; data.nValue=event->value;
 for(int i=0;i<10;++i)data.tail[i]=0;
 sub_00000001400CCE90(event->type, (D2UnitStrc*)context, (EventArgs_1400CCE90*)((int*)&data), 1, 0);
}

