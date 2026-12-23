#include <cstring>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted initializer returns its static object, unused here.
struct IAllocator_415AEB00;struct HeapVtbl {void* slot0;void* (*Allocate)(IAllocator_415AEB00*,unsigned,unsigned);};struct IAllocator_415AEB00 {HeapVtbl* pVtbl;};
extern IAllocator_415AEB00 allocator; // 0x0000000141D0B100
struct Grid {char prefix[8];int width,height,count;char pad14[4];void** cells;int* rowOffsets;};
// Contiguous allocation holds a DWORD row-offset table followed by pointer-sized cells.
// 0x0000000140301BA0
void sub_0000000140301BA0(Grid* self,int width,int height) {
 self->width=width;self->height=height;
 const unsigned rowBytes=static_cast<unsigned>(height)*4;
 sub_00000001407D0100();
 const unsigned bytes=rowBytes+static_cast<unsigned>(width)*static_cast<unsigned>(height)*8;
 auto memory=static_cast<char*>(allocator.pVtbl->Allocate(&allocator,bytes,1));
 std::memset(memory,0,bytes);
 self->rowOffsets=reinterpret_cast<int*>(memory);self->cells=reinterpret_cast<void**>(memory+rowBytes);
 for(int i=0,offset=0;i<height;++i,offset+=width)self->rowOffsets[i]=offset;
 self->count=0;
}


