
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Buffer_105830{unsigned char*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
using Allocate_105830=void*(*)(IAllocator_415AEB00*,unsigned long long,unsigned long long);
inline unsigned char* CopyRange_105830(unsigned char*first,unsigned char*last,unsigned char*out){for(;first!=last;)*out++=*first++;return out;}
// Non-original observed byte-array move/copy and allocator slot ABI.
// 0x0000000140105830
void sub_0000000140105830(Buffer_105830*p,Buffer_105830*source){if(!source->notOwned){p->data=source->data;p->notOwned=0;p->size=source->size;p->capacity=source->capacity;source->data=nullptr;source->size=0;source->capacity=0;return;}p->size=0;auto first=source->data;auto size=source->size;auto end=first+size;if(size>p->capacity||!p->notOwned){auto allocator=sub_0000000140BB4BD0();auto function=reinterpret_cast<Allocate_105830>((*reinterpret_cast<void***>(allocator))[1]);p->data=(unsigned char*)function(allocator,size,16);p->capacity=size;p->notOwned=0;}CopyRange_105830(first,end,p->data);p->size=size;}







