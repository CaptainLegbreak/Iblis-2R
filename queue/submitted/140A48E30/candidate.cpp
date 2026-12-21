// Resizes an array of pointers: erases the tail, or grows (by half again, at least to the size) and zero-fills
// the new values.
#include <string.h>
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Ptr_140A48E30 { void* p; };
struct Array { Ptr_140A48E30* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };
inline void Reserve_140A48E30(Array* self, unsigned long long required)
{
 if(required>self->capacity) {
  auto capacity=(self->capacity>>1)+self->capacity;
  if(capacity<required) capacity=required;
  self->capacity=capacity;
  auto data=static_cast<Ptr_140A48E30*>(sub_0000000140BB4BD0()->Allocate(capacity*8,16));
  auto out=data;
  for(auto p=self->data,end=p+self->size;p!=end;++p,++out) *out=*p;
  if(!self->notOwned) {
   auto old=self->data;
   sub_0000000140BB4BD0()->Free(old);
  }
  self->data=data;
  self->notOwned=0;
 }
}
inline void Erase_140A48E30(Array* self,Ptr_140A48E30* first,Ptr_140A48E30* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Ptr_140A48E30));self->size=first+count-self->data;}}
inline void Construct_140A48E30(Ptr_140A48E30* first,Ptr_140A48E30* last){for(;first!=last;++first)new(first)Ptr_140A48E30();}
// 0x0000000140A48E30
void sub_0000000140A48E30(Array* self,unsigned long long size){if(size<self->size)Erase_140A48E30(self,self->data+size,self->data+self->size);else if(size>self->size){Reserve_140A48E30(self,size);Construct_140A48E30(self->data+self->size,self->data+size);self->size=size;}}
