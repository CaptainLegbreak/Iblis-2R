// iblis: std:c++17
#include <vcruntime_new.h>

// Non-original room graph/pool prefixes; placement array value-initialization naturally retains overflow-safe zeroing.
struct Data{int kind,id;unsigned long long unused,flags;};struct Node{char p[0x40];Data* data;Node* next;};struct Root{char p[8];int count;char pc[4];Node* first;};struct Allocator{virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void S2();virtual void S3();virtual void Free(void*);};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted getter definition returns this pointer, discarded.
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Room;
Room* sub_00000001402F00D0(Room*,int,int);   // 0x00000001402F00D0
// 0x00000001402F0440
void sub_00000001402F0440(Root* root,void* unused,Node* preserved){sub_00000001407D0100();auto count=(long long)root->count;auto raw=((Allocator*)((char*)&allocator))->Allocate(count*sizeof(Node*),8);auto nodes=new(raw)Node*[count]();auto current=root->first;auto remaining=(long long)root->count;if(remaining>0){for(long long i=0;i<remaining;++i){nodes[i]=current;current=current->next;}auto at=nodes;do{if(*at!=preserved){for(int i=0;i<8;++i){auto found=((Node*)sub_00000001402F00D0((Room*)(*at), i, 0));if(found){auto data=found->data;data->flags|=2;data->kind=0x344;data->id=-1;}}}++at;}while(--remaining);}sub_00000001407D0100();if(nodes)((Allocator*)((char*)&allocator))->Free(nodes);}




