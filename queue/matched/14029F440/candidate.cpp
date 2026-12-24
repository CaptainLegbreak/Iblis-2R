// iblis: std:c++17
#include <new>
// Non-original minimal scene/list view; six naturally zero-initialized qword members form two observed rectangle prefixes.
struct Node{union{unsigned long long a;struct{int x,y;};};union{unsigned long long b;struct{int right,bottom;};};union{unsigned long long c;struct{int x2,y2;};};union{unsigned long long d;struct{int right2,bottom2;};};unsigned long long e;union{unsigned long long f;struct{int flag,unused;};};Node* next;Node():a(0),b(0),c(0),d(0),e(0),f(0){}};struct Level{char p[0x204];int flag;};struct Scene{char p[0x60];int x,y,width,height;char p70[0x20];Level* level;};struct State{int flags,count;char p8[0x50];Node* first;};
State* sub_000000014029E6A0(Scene*); // 0x000000014029E6A0
struct HeapInit_14075F1C0;HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs actual submitted definition returns this pointer, ignored here.
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct Allocator{virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);};
// 0x000000014029F440
void sub_000000014029F440(Scene* scene){auto level=scene->level;auto state=sub_000000014029E6A0(scene);state->flags|=1;level->flag=1;auto previous=state->first;state->count=1;sub_000000014075F1C0();auto node=new(((Allocator*)((char*)&allocator))->Allocate(sizeof(Node),16))Node;state->first=node;node->next=previous;state->first->flag=level->flag;state->first->y=scene->y;state->first->bottom=scene->y+scene->height;state->first->x=scene->x;state->first->right=scene->x+scene->width;state->first->y2=scene->y;state->first->bottom2=scene->y+scene->height;state->first->x2=scene->x;state->first->right2=scene->x+scene->width;}


