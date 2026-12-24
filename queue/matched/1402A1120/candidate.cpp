// iblis: std:c++17
#include <new>
#include <cstring>
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs initializer result is unused.
struct Allocator {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
inline void* Allocate(unsigned long long size,unsigned long long alignment){sub_000000014075F1C0();return reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(size,alignment);}
struct Record {int x,y,z;};
struct Object {unsigned count;Record* data;};
// 0x00000001402A1120
Object* sub_00000001402A1120(const Object* source){auto object=new(Allocate(sizeof(Object),16))Object();object->count=source->count;sub_000000014075F1C0();auto count=object->count;auto memory=reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(count*sizeof(Record),4);auto data=new(memory)Record[count]();object->data=data;std::memcpy(data,source->data,object->count*sizeof(Record));return object;}
