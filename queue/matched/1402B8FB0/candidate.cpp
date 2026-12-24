#include <cstring>
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs actual submitted initializer returns its static object, unused here.
struct IAllocator_415AEB00;struct HeapVtbl {void* slot0;void* (*Allocate)(IAllocator_415AEB00*,unsigned,unsigned);};struct IAllocator_415AEB00 {HeapVtbl* pVtbl;};
extern IAllocator_415AEB00 allocator; // 0x0000000141C1BEE0
struct Grid {char prefix[8];int width,height,count;char pad14[4];void** cells;int* rowOffsets;};
// Contiguous allocation holds a DWORD row-offset table followed by pointer-sized cells.
// 0x00000001402B8FB0
void sub_00000001402B8FB0(Grid* self,int width,int height) {
 self->width=width;self->height=height;
 const unsigned rowBytes=static_cast<unsigned>(height)*4;
 sub_000000014075F1C0();
 const unsigned bytes=rowBytes+static_cast<unsigned>(width)*static_cast<unsigned>(height)*8;
 auto memory=static_cast<char*>(allocator.pVtbl->Allocate(&allocator,bytes,1));
 std::memset(memory,0,bytes);
 self->rowOffsets=reinterpret_cast<int*>(memory);self->cells=reinterpret_cast<void**>(memory+rowBytes);
 for(int i=0,offset=0;i<height;++i,offset+=width)self->rowOffsets[i]=offset;
 self->count=0;
}


