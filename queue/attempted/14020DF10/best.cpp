struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct sub_00000001402106E0_Element {void* pUnk00;void* pData;void* pUnk10;long long nCapacity;char aUnknown20[0x80];};
void sub_00000001402106E0(sub_00000001402106E0_Element*,sub_00000001402106E0_Element*); // 0x00000001402106E0
struct Object_140B3AC60;
void sub_0000000140B3AC60(Object_140B3AC60*); // 0x0000000140B3AC60
struct Array {void* data;unsigned long long size;long long capacity;};
struct Object {char base[0xe8];Array first,second;sub_00000001402106E0_Element* data;unsigned long long size;long long capacity;};
inline void Release(Array* array){if(array->capacity>=0){auto old=array->data;sub_0000000140B3AC60()->Free(old);array->data=nullptr;}}
// 0x000000014020DF10
void sub_000000014020DF10(Object* self){sub_00000001402106E0(self->data,self->data+self->size);if(self->capacity>=0){auto old=self->data;sub_0000000140B3AC60()->Free(old);self->data=nullptr;}Release(&self->second);Release(&self->first);sub_0000000140B3AC60(reinterpret_cast<Object_140B3AC60*>(self));}
