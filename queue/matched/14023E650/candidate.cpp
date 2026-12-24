#include <intrin.h>

#include <new>
#include <cstring>
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs initializer result is unused.
struct Allocator {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
inline void* Allocate(unsigned long long size,unsigned long long alignment){sub_000000014075F1C0();return reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(size,alignment);}
struct Node {int id,value;unsigned char first,second,third;Node* next;};
struct Object {char pad[0x68];Node* first;Node* last;int count;};
// 0x000000014023E650
Node* sub_000000014023E650(Object* self,int id,int value,unsigned char first,unsigned char second,unsigned char third){for(auto p=self->first;p;p=p->next)if(p->id==id)return nullptr;auto memory=Allocate(sizeof(Node),16);
// non-original zero-code compiler boundary models late-LTCG placement construction after allocation.
_ReadWriteBarrier();Node temp;temp.id=id;temp.value=value;temp.first=first;temp.second=second;temp.third=third;temp.next=nullptr;auto node=new(memory)Node(temp);if(self->last)self->last->next=node;else self->first=node;++self->count;self->last=node;return node;}

