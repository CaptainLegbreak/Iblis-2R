#include <new>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
void sub_000000014008F8C0(unsigned long long*,const unsigned long long*); // 0x000000014008F8C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Target_C2D740{virtual void Destroy(int);};
struct Element_C2D740{unsigned long long word;char storage[32];Element_C2D740(Element_C2D740&&other):word(1){sub_000000014008F8C0(&word,&other.word);}~Element_C2D740(){auto target=(*(unsigned char*)&word&1)?(Target_C2D740*)(word&~1ull):(Target_C2D740*)this;if(target){target->Destroy(0);sub_000000014005F1C0((Tagged14005F1C0*)this);}}};
inline void DestroyRange_C2D740(Element_C2D740*first,Element_C2D740*last){for(;first!=last;++first)first->~Element_C2D740();}
struct Array_C2D740{Element_C2D740*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
using Allocate_C2D740=void*(*)(IAllocator_415AEB00*,unsigned long long,unsigned long long);
// Non-original inferred40-byte callable array reserve with actual move helper and callable destruction boundaries.
// 0x0000000140C2D740
void sub_0000000140C2D740(Array_C2D740*p,unsigned long long required){if(required>p->capacity){auto capacity=(p->capacity>>1)+p->capacity;if(capacity<required)capacity=required;p->capacity=capacity;auto allocator=sub_0000000140BB4BD0();auto allocate=reinterpret_cast<Allocate_C2D740>((*reinterpret_cast<void***>(allocator))[1]);auto data=(Element_C2D740*)allocate(allocator,capacity*sizeof(Element_C2D740),16);{auto first=p->data;auto last=first+p->size;auto out=data;for(;first!=last;++out,++first)new(out)Element_C2D740(static_cast<Element_C2D740&&>(*first));}DestroyRange_C2D740(p->data,p->data+p->size);if(!p->notOwned){auto old=p->data;sub_0000000140BB4BD0()->Free(old);}p->data=data;p->notOwned=0;}}




