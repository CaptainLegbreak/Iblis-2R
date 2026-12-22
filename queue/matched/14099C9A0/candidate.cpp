struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Info_99CA90{unsigned long long size,alignment;bool inlineAllowed;};
struct Target_99CA90{virtual void Destroy(int);virtual void Slot1();virtual Info_99CA90*Info(Info_99CA90*);virtual void Slot3();virtual void Clone(void*);};
struct Callable_99CA90{unsigned long long word;char storage[0x20];Target_99CA90*Target(){return (*(unsigned char*)&word&1)?(Target_99CA90*)(word&~1ull):(Target_99CA90*)this;}};
struct Object_14099C9A0{char pad[0x38];Callable_99CA90 callable;};
using Allocate_99CA90=void*(*)(IAllocator_415AEB00*,unsigned long long,unsigned long long);
// Non-original observed type-erased callable assignment: metadata determines inline versus allocated copy destination.
// 0x000000014099C9A0
Object_14099C9A0*sub_000000014099C9A0(Object_14099C9A0*p,Callable_99CA90*source){auto dest=&p->callable;if(source!=dest){auto old=dest->Target();if(old){old->Destroy(0);sub_000000014005F1C0((Tagged14005F1C0*)dest);}auto target=source->Target();if(target){Info_99CA90 info;target->Info(&info);auto size=info.size;void*where;if(info.inlineAllowed&&size<=40&&info.alignment<=8)where=dest;else{auto allocator=sub_0000000140BB4BD0();auto alloc=reinterpret_cast<Allocate_99CA90>((*reinterpret_cast<void***>(allocator))[1]);where=alloc(allocator,size,16);if(where!=dest)dest->word=(unsigned long long)where|1;}target->Clone(where);}}return p;}
