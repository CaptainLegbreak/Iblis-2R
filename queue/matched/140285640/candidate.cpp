#include <intrin.h>

#include <new>
#include <cstring>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs initializer result is unused.
struct Allocator {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
inline void* Allocate(unsigned long long size,unsigned long long alignment){sub_00000001407D0100();return reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(size,alignment);}
struct Node {int id,value;unsigned char first,second,third;Node* next;};
struct Object {char pad[0x68];Node* first;Node* last;int count;};
// 0x0000000140285640
Node* sub_0000000140285640(Object* self,int id,int value,unsigned char first,unsigned char second,unsigned char third){for(auto p=self->first;p;p=p->next)if(p->id==id)return nullptr;auto memory=Allocate(sizeof(Node),16);
// non-original zero-code compiler boundary models late-LTCG placement construction after allocation.
_ReadWriteBarrier();Node temp;temp.id=id;temp.value=value;temp.first=first;temp.second=second;temp.third=third;temp.next=nullptr;auto node=new(memory)Node(temp);if(self->last)self->last->next=node;else self->first=node;++self->count;self->last=node;return node;}

