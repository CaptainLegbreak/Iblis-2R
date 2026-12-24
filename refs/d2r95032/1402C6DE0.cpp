// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Record {unsigned long long words[8];};
// Opaque64-byte records and inlinecapacity15 are the copy constructor's proved extent.
struct Object {int type;int pad4;Record* data;unsigned long long size;long long capacity;Record local[15];Object(const Object& source);};
// 0x00000001402C6DE0
Object::Object(const Object& source):type(source.type),data(local),size(0),capacity(static_cast<long long>(0x800000000000000full)) {
 const Record* first=source.data;const Record* end=(source.data)+source.size;auto count=end-first;
 if(count) {
  if(static_cast<unsigned long long>(count)>15) {
   auto alloc=sub_0000000140BB4BD0();data=static_cast<Record*>(alloc->Allocate(count*64,16));capacity=count&0x7fffffffffffffffull;
  }
  auto output=data;for(auto p=first;p!=end;++p,++output)new(output)Record(*p);
  size=count;
 }
}
