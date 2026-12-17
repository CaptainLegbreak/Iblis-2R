// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_69B10{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
unsigned long long*sub_000000014006B8F0(unsigned long long*,const unsigned long long*); // 0x000000014006B8F0
// iblis: differs actual verified move entry returns destination, ignored here.
struct Payload_69B10{virtual void Destroy(int);};
struct Value_69B10{unsigned long long tag;unsigned char storage[32];};
struct Array_69B10{Value_69B10*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;Value_69B10&operator[](unsigned long long i){return data[i];}};
inline void Move_69B10(Value_69B10*out,const Value_69B10*source){new(out)Value_69B10;sub_000000014006B8F0(&out->tag,&source->tag);}
inline void DestroyRange_69B10(Value_69B10*first,Value_69B10*last){while(first!=last){auto address=(unsigned long long)first;auto object=(Payload_69B10*)((*(unsigned char*)&first->tag&1)?first->tag&~1ULL:address);if(object){object->Destroy(0);sub_000000014005F1C0((Tagged14005F1C0*)first);}++first;}}
inline void Reserve_69B10(Array_69B10*p,unsigned long long required){if(required>p->capacity){auto capacity=(p->capacity>>1)+p->capacity;if(capacity<required)capacity=required;p->capacity=capacity;auto allocator=(Allocator_69B10*)sub_0000000140BB4BD0();auto data=(Value_69B10*)allocator->Allocate(capacity*40,16);auto out=data;auto first=p->data;auto last=first+p->size;while(first!=last){Move_69B10(out,first);++out;++first;}DestroyRange_69B10(p->data,p->data+p->size);if(!p->notOwned){auto old=p->data;((Allocator_69B10*)sub_0000000140BB4BD0())->Free(old);}p->notOwned=0;p->data=data;}}
// Non-original inferred callable-array move append. Actual canonical move/reset entries implement payload lifetime; raw40-byte Value storage is independently established by the move entry's inline-size limit. Physical integer address tag decoding retains native nullable owner semantics.
// 0x0000000140069B10
void sub_0000000140069B10(Array_69B10*p,Value_69B10&&value){auto source=&value;auto index=(unsigned long long)((long long)((unsigned long long)source-(unsigned long long)p->data)/40);auto capacity=p->capacity;if(p->size==capacity)Reserve_69B10(p,capacity+1);auto out=p->data+p->size;if(index<p->size)source=&(*p)[index];Move_69B10(out,source);++p->size;}

