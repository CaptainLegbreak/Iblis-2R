struct _RTL_SRWLOCK{void* value;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Array{Array* next;};struct Pool{char prefix[0xC0];Array* head;};struct Pending{char prefix[0x30];Array* head;unsigned count;};
// 0x000000014073ABC0
void sub_000000014073ABC0(void*,Pool* pool,Pending* pending,_RTL_SRWLOCK* lock){if(pending->head){if(lock){AcquireSRWLockExclusive(lock);auto node=pending->head;node->next=pool->head;pool->head=node;ReleaseSRWLockExclusive(lock);}else{auto node=pending->head;node->next=pool->head;pool->head=node;}pending->head=nullptr;}pending->count=0;}
