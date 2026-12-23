// iblis: std:c++17
#include <new>
#include <cstring>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs initializer result is unused.
struct Allocator {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Grid{char prefix[8];int width,height,count;char pad14[4];unsigned long long*cells;int*rowOffsets;};
struct Region{int x,y,width,height;};
// 0x0000000140301C50
void sub_0000000140301C50(Grid*self,unsigned long long*data,Region*region,int stride){self->width=region->width;self->height=region->height;self->cells=data+static_cast<long long>(stride*region->y)+region->x;sub_00000001407D0100();auto n=static_cast<long long>(region->height);auto memory=reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(n*sizeof(int),4);auto offsets=new(memory)int[n]();auto rows=static_cast<long long>(region->height);self->rowOffsets=offsets;int offset=0;if(rows>0)for(long long row=0;row<rows;++row,offset+=stride)self->rowOffsets[row]=static_cast<int>(offset);self->count=1;}
