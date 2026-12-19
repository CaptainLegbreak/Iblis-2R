struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_1413DD2B0 {char* pData;unsigned long long nSize;long long nCapacity;};
struct Entry_14030DC40 {unsigned long long nKey;String_1413DD2B0 tName;char unk20[16];String_1413DD2B0 tValue;char unk48[16];};
void sub_000000014030DC40(Entry_14030DC40*,Entry_14030DC40*); // 0x000000014030DC40
struct Strings {String_1413DD2B0 value;char local[16];};
struct Object {char pad[8];Entry_14030DC40* data;unsigned long long size;long long capacity;Strings first,second,third;};
inline void Free(String_1413DD2B0* s){if(s->nCapacity>=0){auto data=s->pData;sub_0000000140BB4BD0()->Free(data);}}
// 0x000000014030DB00
void sub_000000014030DB00(Object* self){Free(&self->third.value);Free(&self->second.value);Free(&self->first.value);sub_000000014030DC40(self->data,self->data+self->size);if(self->capacity>=0){auto old=self->data;sub_0000000140BB4BD0()->Free(old);self->data=nullptr;}}
