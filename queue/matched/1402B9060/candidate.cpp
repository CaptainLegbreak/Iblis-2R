// iblis: std:c++17
#include <new>
#include <cstring>
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs initializer result is unused.
struct Allocator {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct Grid{char prefix[8];int width,height,count;char pad14[4];unsigned long long*cells;int*rowOffsets;};
struct Region{int x,y,width,height;};
// 0x00000001402B9060
void sub_00000001402B9060(Grid*self,unsigned long long*data,Region*region,int stride){self->width=region->width;self->height=region->height;self->cells=data+static_cast<long long>(stride*region->y)+region->x;sub_000000014075F1C0();auto n=static_cast<long long>(region->height);auto memory=reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(n*sizeof(int),4);auto offsets=new(memory)int[n]();auto rows=static_cast<long long>(region->height);self->rowOffsets=offsets;int offset=0;if(rows>0)for(long long row=0;row<rows;++row,offset+=stride)self->rowOffsets[row]=static_cast<int>(offset);self->count=1;}
