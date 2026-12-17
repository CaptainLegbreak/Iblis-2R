union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Non-original observed allocator and type-erased object ABI prefixes.
struct Allocator_4EDE20{virtual void Slot0();virtual void* Allocate(unsigned long long,int);};
struct Info_4EDE20{unsigned long long size,alignment;bool inlineAllowed;};
struct Object_4EDE20{virtual void Destroy(int);virtual void Slot1();virtual Info_4EDE20 Info();virtual void Slot3();virtual void CopyInto(void*);};
struct Holder_4EDE20{Tagged14005F1C0 tag;char storage[32];};
inline Object_4EDE20* Unwrap_4EDE20(Holder_4EDE20* p){return (Object_4EDE20*)(p->tag.bHeap?p->tag.nValue&~1ull:(unsigned long long)p);}
// Assigns a tagged type-erased object, selecting inline storage when its descriptor permits.
// 0x00000001404EDE20
Holder_4EDE20* sub_00000001404EDE20(Holder_4EDE20* target,Holder_4EDE20* source){if(source!=target){Object_4EDE20* current=Unwrap_4EDE20(target);if(current){current->Destroy(0);sub_000000014005F1C0(&target->tag);}Object_4EDE20* object=Unwrap_4EDE20(source);if(object){Info_4EDE20 info=object->Info();const unsigned long long size=info.size;void* memory;if(info.inlineAllowed&&size<=40&&info.alignment<=8)memory=target;else{auto allocator=(Allocator_4EDE20*)sub_0000000140BB4BD0();memory=allocator->Allocate(size,16);if(memory!=target)target->tag.nValue=(unsigned long long)memory|1;}object->CopyInto(memory);}}return target;}




