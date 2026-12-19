#include "D2Assert.h"
struct EventData_1400FA9D0 { unsigned char pad[6]; unsigned char type,index,value; };
void sub_00000001400CCE90(int type,void* context,int* data,int count,int flags); // 0x00000001400CCE90
// 0x00000001400FA9D0
void sub_00000001400FA9D0(void* context,const EventData_1400FA9D0* event)
{
 D2_ASSERT(context);
 struct Data { int nIndex,nUnused; unsigned long long nValue; int tail[10]; } data;
 data.nIndex=event->index; data.nUnused=0; data.nValue=event->value;
 for(int i=0;i<10;++i)data.tail[i]=0;
 sub_00000001400CCE90(event->type,context,(int*)&data,1,0);
}

