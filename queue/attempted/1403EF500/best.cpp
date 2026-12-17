#include <cstdint>
union Tagged14005F1C0 {unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Vtable {void* (*Destroy)(void*,unsigned);void* (*Invoke)(void*,const int*,const int*);};
extern const Vtable g_00000001417338D8; // 0x00000001417338D8
// Verified vtable slots005F330 /406270; native caller and3772D0 prove Invoke returns the found entry despite old void wrapper declaration.
// Partial callable model includes only observed tag/vtable and owner capture. Full SBO extent remains unknown; no storage added from frame size alone.
struct Callable {Tagged14005F1C0 tag;void* owner;Callable(void* value):owner(value){tag.nValue=reinterpret_cast<std::uintptr_t>(&g_00000001417338D8);}void* Get(){return tag.bHeap?reinterpret_cast<void*>(tag.nValue&~1ull):this;}~Callable(){auto base=Get();if(base){(*static_cast<const Vtable**>(base))->Destroy(base,0);sub_000000014005F1C0(&tag);}}void* Invoke(const int* id,const int* type){auto base=Get();return (*static_cast<const Vtable**>(base))->Invoke(base,id,type);}};
struct Spec {int id,type;unsigned char format;};
// 0x00000001403EF500
void* sub_00000001403EF500(void* owner,const Spec* spec){Callable callback(owner);void* result=nullptr;if(spec->format==2){int type=spec->type;int id=spec->id;result=callback.Invoke(&id,&type);}return result;}
