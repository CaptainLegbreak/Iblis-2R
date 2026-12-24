// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slot0;
    void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct ByteArray_0000000140C988F0
{
    unsigned char* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};
void sub_0000000140C988F0(ByteArray_0000000140C988F0*, unsigned char*);   // 0x0000000140C988F0
// iblis: differs this unit's own view of the types; same registers and sizes
inline bool HasSlack(ByteArray_0000000140C988F0* array)
{
    auto capacity = array->nCapacity;
    return array->nCount < capacity;
}
inline void ResetStorage(ByteArray_0000000140C988F0* array)
{
    array->pData = nullptr;
    array->nCapacity = 0;
}
// 0x0000000140C98490
void sub_0000000140C98490(ByteArray_0000000140C988F0* self) {
 constexpr auto mask=0x7fffffffffffffffull;
 if(HasSlack(self) && !self->bNotOwned) {
  auto count=self->nCount;
  if(count) {
   auto a=sub_0000000140B3AC60();
   auto data=static_cast<unsigned char*>(a->pVtbl->Alloc(a,count*0x1E8,16));
   sub_0000000140C988F0(self,data);
   self->pData=data;self->nCapacity=self->nCount;self->bNotOwned=0;
  } else {
   if(!self->bNotOwned){auto old=self->pData;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,old);}
   ResetStorage(self);
  }
 }
}
