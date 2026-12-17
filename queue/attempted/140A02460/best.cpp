#include <string.h>
struct Alloc_A02460{void*slot0;void*(*Allocate)(Alloc_A02460*,unsigned int);void(*Free)(Alloc_A02460*,void*);void*(*Resize)(Alloc_A02460*,unsigned int,unsigned int,void*);};
struct Bits_A02460{unsigned int pad0,capacity;unsigned char*data;};
// Non-original inferred bit-storage growth and direct callback-table allocator ABI.
// 0x0000000140A02460
int sub_0000000140A02460(Bits_A02460*p,unsigned int required,Alloc_A02460*allocator){unsigned int oldBytes=(p->capacity+7)>>3;unsigned int bytes=(required+7)>>3;if(bytes<=oldBytes)return 0;bytes=(bytes+7)&~7u;auto old=p->data;unsigned char*data;if(bytes){if(!oldBytes){data=(unsigned char*)allocator->Allocate(allocator,bytes);if(!data){p->data=nullptr;return 64;}}else{data=(unsigned char*)allocator->Resize(allocator,oldBytes,bytes,old);if(!data){p->data=old;return 64;}}if(bytes>oldBytes)memset(data+oldBytes,0,(unsigned long long)bytes-oldBytes);}else{if(old)allocator->Free(allocator,old);data=nullptr;}p->data=data;p->capacity=bytes*8;return 0;}
