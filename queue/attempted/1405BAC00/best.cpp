struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Inner_1405A26B0;
void sub_0000000140088E90(Inner_1405A26B0*,Inner_1405A26B0*); // 0x0000000140088E90
struct Buffer_1405BAC00{void* data;long long size,capacity;void Free(){if(capacity>=0){auto memory=data;sub_0000000140BB4BD0()->Free(memory);data=nullptr;}}};
void sub_00000001405BC490(Buffer_1405BAC00*,const Buffer_1405BAC00*); // 0x00000001405BC490
// non-original: inferred nested copy-assignment boundary with actual observed allocator/copy operations.
struct Nested_1405BAC00{char inner[0xB8];int value;unsigned int padding;Buffer_1405BAC00 buffer;unsigned char flag;Nested_1405BAC00& operator=(const Nested_1405BAC00& other){sub_0000000140088E90((Inner_1405A26B0*)this,(Inner_1405A26B0*)&other);auto source=&other.buffer;value=other.value;buffer.Free();sub_00000001405BC490(&buffer,source);flag=*((const unsigned char*)source+0x18);return *this;}};
struct Object_1405BAC00{int kind;unsigned int padding;Nested_1405BAC00 inner;Object_1405BAC00& operator=(const Object_1405BAC00&);};
// 0x00000001405BAC00
Object_1405BAC00& Object_1405BAC00::operator=(const Object_1405BAC00& other){kind=other.kind;inner=other.inner;return *this;}

