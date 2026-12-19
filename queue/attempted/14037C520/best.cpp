#include <new>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs initializer result unused.
struct Heap;struct Vtable{void*slot0;void*(*Allocate)(Heap*,unsigned,unsigned);};struct Heap{Vtable*vtable;};
extern Heap g_0000000141D0B100; // 0x0000000141D0B100
// iblis: differs actual allocator virtualslot8 view.
struct Node{int key,id;void*first,*second,*third;Node*next;Node():first(nullptr),second(nullptr),third(nullptr){}};
struct Object{char pad[0x1b0];Node**lists;};
// 0x000000014037C520
Node* sub_000000014037C520(Object*object,int list,int key,int id,int create){int found=0;Node*previous=nullptr;auto current=object->lists[list];while(current){if(key==current->key&&id==current->id){found=1;break;}if(key>current->key)break;previous=current;current=current->next;}if(!create)return found?current:nullptr;if(!found){sub_00000001407D0100();auto node=new(g_0000000141D0B100.vtable->Allocate(&g_0000000141D0B100,sizeof(Node),16))Node;node->key=key;node->id=id;node->next=current;if(previous)previous->next=node;else object->lists[list]=node;current=node;}return current;}
