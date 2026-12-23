// iblis: std:c++17
#include <new>
#include <cstring>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs initializer result is unused.
struct Allocator {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
inline void* Allocate(unsigned long long size,unsigned long long alignment){sub_00000001407D0100();return reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(size,alignment);}
struct Record {int x,y,z;};
struct Object {unsigned count;Record* data;};
// 0x00000001402E8F30
Object* sub_00000001402E8F30(const Object* source){auto object=new(Allocate(sizeof(Object),16))Object();object->count=source->count;sub_00000001407D0100();auto count=object->count;auto memory=reinterpret_cast<Allocator*>((char*)&allocator)->Allocate(count*sizeof(Record),4);auto data=new(memory)Record[count]();object->data=data;std::memcpy(data,source->data,object->count*sizeof(Record));return object;}
