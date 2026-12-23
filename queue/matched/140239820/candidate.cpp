#include <cstdint>
struct IAllocator{virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator;
extern DefaultAllocator g_DefaultAllocator; // 0x141F2E6B8
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern IAllocator* g_pAllocator; // 0x141F2E780
inline void* Allocate(unsigned long long size){auto allocator=g_pAllocator;if(!allocator){*reinterpret_cast<const void**>(&g_DefaultAllocator)=(char*)g_0000000141788AB8;allocator=reinterpret_cast<IAllocator*>(&g_DefaultAllocator);g_pAllocator=allocator;}return allocator->Allocate(size,16);}
// non-original: initialized intrusive-link prefix and defined low32/integer address-displacement views, not a complete original container declaration.
struct Link{Link* next;uintptr_t previous;Link():next(nullptr),previous(0){}void Unlink(){if(next){Link* p;if(!(previous&1)&&previous){int displacement=(unsigned)(uintptr_t)this-(unsigned)next->previous;p=reinterpret_cast<Link*>(previous+(intptr_t)displacement);}else p=reinterpret_cast<Link*>(previous&~uintptr_t(1));p->next=next;next->previous=previous;next=nullptr;previous=0;}}};
inline Link* Previous(Link* head,uintptr_t previous,int offset){if(!(previous&1)&&previous){if(offset<0)offset=(unsigned)(uintptr_t)head-(unsigned)head->next->previous;return reinterpret_cast<Link*>(previous+(intptr_t)offset);}return reinterpret_cast<Link*>(previous&~uintptr_t(1));}
// non-original: volatile offset view retains the two observed offset snapshots around link mutation.
struct List{volatile int offset;char pad[4];Link head;};
struct Node{uintptr_t uninitialized;Link first,second,third;static void* operator new(unsigned long long size)noexcept{return Allocate(size);}};
// 0x140239820
Node* sub_0000000140239820(void*,List* list){Node* node=new Node;Link* link;if(node)link=reinterpret_cast<Link*>(reinterpret_cast<uintptr_t>(node)+(intptr_t)list->offset);else link=&list->head;link->Unlink();Link* head=&list->head;link->next=head;link->previous=head->previous;uintptr_t previous=head->previous;int offset=list->offset;Link* p=Previous(head,previous,offset);p->next=link;head->previous=reinterpret_cast<uintptr_t>(node);return node;}
