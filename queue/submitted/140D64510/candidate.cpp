#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Weak{void*object;void*control;Weak(Weak&&other):object(other.object),control(other.control){other.control=nullptr;}};
struct Shared{void*object;void*control;Shared(Shared&&other):object(other.object),control(other.control){other.object=nullptr;other.control=nullptr;}};
struct Object_140D60D20{Weak weak;Shared shared;Object_140D60D20(Object_140D60D20&&)=default;};
void sub_0000000140D60D20(Object_140D60D20*); // 0x0000000140D60D20
extern void* g_0000000141717548[]; // 0x0000000141717548
extern void* g_00000001417A2FB0[]; // 0x00000001417A2FB0
struct Tail{Object_140D60D20 refs;char unknown20[8];int code;Tail(Tail&&other):refs(static_cast<Object_140D60D20&&>(other.refs)),code(other.code){}};
struct Capture{void*owner;Tail tail;};
struct Callable{const void*vtable;void*owner;Tail tail;Callable(Capture&source):vtable(g_0000000141717548),owner(source.owner),tail(static_cast<Tail&&>(source.tail)){vtable=g_00000001417A2FB0;}};
struct Tagged{unsigned long long value;};
// Inferred allocated64B callable physical capture move; actual field offsets and allocation extent observed. Unknown gaps are not initialized or read.
// 0x0000000140D64510
Tagged* sub_0000000140D64510(Tagged*self,Capture*source){self->value=1;auto allocator=sub_0000000140BB4BD0();auto fn=reinterpret_cast<void*(*)(IAllocator_415AEB00*,unsigned long long,unsigned long long)>((*reinterpret_cast<void***>(allocator))[1]);auto memory=static_cast<Callable*>(fn(allocator,64,16));if(static_cast<void*>(memory)!=self)self->value=reinterpret_cast<unsigned long long>(memory)|1;new(memory)Callable(*source);sub_0000000140D60D20(&source->tail.refs);return self;}

