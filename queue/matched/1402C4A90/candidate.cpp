struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_14134E930 {char* pData;unsigned long long nSize;long long nCapacity;};
struct Entry_1402C4BD0 {unsigned long long nKey;String_14134E930 tName;char unk20[16];String_14134E930 tValue;char unk48[16];};
void sub_00000001402C4BD0(Entry_1402C4BD0*,Entry_1402C4BD0*); // 0x00000001402C4BD0
struct Strings {String_14134E930 value;char local[16];};
struct Object {char pad[8];Entry_1402C4BD0* data;unsigned long long size;long long capacity;Strings first,second,third;};
inline void Free(String_14134E930* s){if(s->nCapacity>=0){auto data=s->pData;sub_0000000140B3AC60()->Free(data);}}
// 0x00000001402C4A90
void sub_00000001402C4A90(Object* self){Free(&self->third.value);Free(&self->second.value);Free(&self->first.value);sub_00000001402C4BD0(self->data,self->data+self->size);if(self->capacity>=0){auto old=self->data;sub_0000000140B3AC60()->Free(old);self->data=nullptr;}}
