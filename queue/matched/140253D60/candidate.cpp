struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct sub_0000000140256FB0_Element {void* pUnk00;void* pData;void* pUnk10;long long nCapacity;char aUnknown20[0x80];};
void sub_0000000140256FB0(sub_0000000140256FB0_Element*,sub_0000000140256FB0_Element*); // 0x0000000140256FB0
struct Object_1402535D0;
void sub_00000001402535D0(Object_1402535D0*); // 0x00000001402535D0
struct Array {void* data;unsigned long long size;long long capacity;};
struct Object {char base[0xe8];Array first,second;sub_0000000140256FB0_Element* data;unsigned long long size;long long capacity;};
inline void Release(Array* array){if(array->capacity>=0){auto old=array->data;sub_0000000140BB4BD0()->Free(old);array->data=nullptr;}}
// 0x0000000140253D60
void sub_0000000140253D60(Object* self){sub_0000000140256FB0(self->data,self->data+self->size);if(self->capacity>=0){auto old=self->data;sub_0000000140BB4BD0()->Free(old);self->data=nullptr;}Release(&self->second);Release(&self->first);sub_00000001402535D0(reinterpret_cast<Object_1402535D0*>(self));}
