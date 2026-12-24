// iblis: std:c++17
extern "C" void* memset(void*,int,unsigned long long);
struct Vertex{int x,y;unsigned char direction;char pad9[3];unsigned flags;Vertex*next;};struct Rect{int x,y,width,height;};struct Orth{void*object;int direction,preset,init;Rect*box;Orth*next;};
struct Allocator{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
void sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs this unit declares it on its own view of the same types
__forceinline Vertex* AllocVertex(){sub_000000014075F1C0();auto p=static_cast<Vertex*>(reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(sizeof(Vertex),16));memset(p,0,sizeof(Vertex));return p;}
void sub_00000001402B9150(Vertex*,Rect*,unsigned char,Orth*); // 0x00000001402B9150
inline void MakeRelative(Rect*c,Vertex*first){Vertex*v=first;do{v->x-=c->x;v->y-=c->y;v=v->next;}while(v!=first);}
// Full primary DrlgVer.cpp205..249 CreateVertices+AllocVertex41/MakeRelative192. COMPLETEowned468B function neverreads orforwardsincomingR8; allfourvertices zero-direction, realOrth staysslotR9. Retainoriginalthirdgapformal unused, not an inventedcarrier/omittedinput. Currentsole sourcecallOutdoor passesreal0. CompleteownedSplit585 likewiseignoresdirection; keepFULLfour-slotcall withreal0, no falsehelperparity/privatebody.
// 0x00000001402B93A0
void sub_00000001402B93A0(Vertex**out,Rect*c,unsigned char unusedDirection,Orth*orth){ Rect*& l_c = c;--l_c->width;--l_c->height;for(Orth*shrink=orth;shrink;shrink=shrink->next){--shrink->box->width;--shrink->box->height;}Vertex*v0=AllocVertex();*out=v0;v0->x=l_c->x;v0->y=l_c->y+l_c->height;Vertex*v1=AllocVertex();v0->next=v1;v1->x=l_c->x;v1->y=l_c->y;Vertex*v2=AllocVertex();v1->next=v2;v2->x=l_c->x+l_c->width;v2->y=l_c->y;Vertex*v3=AllocVertex();v2->next=v3;v3->x=l_c->x+l_c->width;v3->y=l_c->y+l_c->height;v3->next=*out;sub_00000001402B9150(*out,l_c,0,orth);MakeRelative(l_c,*out);++l_c->width;++l_c->height;for(Orth*grow=orth;grow;grow=grow->next){++grow->box->width;++grow->box->height;}}
