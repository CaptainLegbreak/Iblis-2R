#include <new>
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs initializer result unused.
struct Heap;struct Vtable{void*slot0;void*(*Allocate)(Heap*,unsigned,unsigned);};struct Heap{Vtable*vtable;};
extern Heap g_0000000141C1BEE0; // 0x0000000141C1BEE0
// iblis: differs actual allocator virtualslot8 view.
struct Node{int key,id;void*first,*second,*third;Node*next;Node():first(nullptr),second(nullptr),third(nullptr){}};
struct Object{char pad[0x1b0];Node**lists;};
// 0x0000000140330E30
Node* sub_0000000140330E30(Object*object,int list,int key,int id,int create){int found=0;Node*previous=nullptr;auto current=object->lists[list];while(current){if(key==current->key&&id==current->id){found=1;break;}if(key>current->key)break;previous=current;current=current->next;}if(!create)return found?current:nullptr;if(!found){sub_000000014075F1C0();auto node=new(g_0000000141C1BEE0.vtable->Allocate(&g_0000000141C1BEE0,sizeof(Node),16))Node;node->key=key;node->id=id;node->next=current;if(previous)previous->next=node;else object->lists[list]=node;current=node;}return current;}
