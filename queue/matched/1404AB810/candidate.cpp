struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
extern "C" void* memcpy(void*,const void*,unsigned long long);
struct Buffer_1404AB810 {
 char* pData; unsigned long long nSize,nCapacity; char storage[0x200];
 Buffer_1404AB810(const char*,const char*);
};
// 0x00000001404AB810
Buffer_1404AB810::Buffer_1404AB810(const char* pFirst,const char* pLast)
{
 nSize=0; pData=storage; nCapacity=0x8000000000000200ULL;
 unsigned long long nLength=pLast-pFirst;
 if(nLength) {
  if(nLength>0x200) {
   struct Allocator { struct VTable { void* pSlot0; void* (*Alloc)(Allocator*,unsigned long long,unsigned long long); }* pVTable; };
   Allocator* pAllocator=(Allocator*)sub_0000000140B3AC60();
   auto pfnAlloc=pAllocator->pVTable->Alloc;
   pData=(char*)pfnAlloc(pAllocator,nLength,16);
   nCapacity=nLength&0x7FFFFFFFFFFFFFFFULL;
  }
  memcpy(pData,pFirst,nLength);
  nSize=nLength;
 }
}
