#include <utility>
struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Object{virtual void Destroy(int);};
struct Payload_1413832F0{unsigned long long nValue;char aStorage[0x20];Payload_1413832F0(const Payload_1413832F0&); // 0x000000014008D6F0
~Payload_1413832F0(){auto object=(*reinterpret_cast<const unsigned char*>(&nValue)&1)?reinterpret_cast<Object*>(nValue&~1ull):reinterpret_cast<Object*>(this);if(object){object->Destroy(0);sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));}}};
struct Container;
bool sub_0000000140C51170(Container*,unsigned long long*,unsigned long long*,unsigned long long*,Payload_1413832F0); // 0x0000000140C51170
using Range=std::pair<unsigned long long*,unsigned long long*>;
struct Container{unsigned long long*data;Range Insert(unsigned long long*); // 0x0000000140C52210
};
// Inferred by-value40B callable and ordinary member8B-element insert range. Extent grounded by full08D6F0 sizeof payload40 and actual16B output range writes.
// 0x0000000140C512D0
void sub_0000000140C512D0(unsigned long long key,Container*self,Payload_1413832F0 payload){unsigned long long index,other;if(!sub_0000000140C51170(self,&key,&index,&other,payload)){auto range=self->Insert(self->data+index);if(range.first==range.second)*range.second=key;else *range.first=key;}}

