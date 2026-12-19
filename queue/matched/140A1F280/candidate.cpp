extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
struct Node_A1F280{Node_A1F280* next;Node_A1F280* prev;};
struct Lists_A1F280{Node_A1F280 ordinary,special;unsigned int ordinaryCount,specialCount;unsigned long long bytes;};
struct Item_A1F280{unsigned int kind,pad4;unsigned long long handle,size;char pad18[0x18];Node_A1F280 node;};
struct PrepareTable_A1F280{void* slots[35];void(*Prepare)(void*,int,void*);};
struct Preparer_A1F280{PrepareTable_A1F280* table;};
// Non-original observed locked-queue and callback ABI prefix views.
struct Owner_A1F280{char pad0[0xc8];Preparer_A1F280* preparer;char padD0[0x20];Lists_A1F280 lists;char criticalSection[40];char pad148[0x28];bool special;};
struct Lock_A1F280{void* lock;Lock_A1F280(void* p):lock(p){if(lock)EnterCriticalSection(lock);}~Lock_A1F280(){if(lock)LeaveCriticalSection(lock);}};
// Enqueues an item under the owner lock, optionally preparing its special handle first.
// 0x0000000140A1F280
void sub_0000000140A1F280(Owner_A1F280* owner,Item_A1F280* item){Lock_A1F280 guard(owner->criticalSection);if(item){if(owner->special){item->kind=1;Preparer_A1F280* p=owner->preparer;p->table->Prepare(p,1,&item->handle);}Lists_A1F280* list=&owner->lists;Node_A1F280* node=&item->node;if(!item->kind){node->prev=&list->ordinary;node->next=list->ordinary.next;list->ordinary.next->prev=node;++list->ordinaryCount;list->ordinary.next=node;list->bytes+=item->size;}else{node->prev=&list->special;node->next=list->special.next;list->special.next->prev=node;++list->specialCount;list->special.next=node;}}}


