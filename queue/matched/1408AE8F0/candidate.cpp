extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Element_1406F5AA0 { char _unk0x00[0x20]; };
struct Vector_1406F95D0 { Element_1406F5AA0* pBegin; Element_1406F5AA0* pEnd; Element_1406F5AA0* pCapacity; };
struct Context_1408AE8F0 { char unk0[0x20]; char first[0x18]; Vector_1406F95D0 entries; };
struct Pool_1406F90A0;
struct Registry_1406F90A0
{
    Pool_1406F90A0& Assure();   // 0x00000001406F90A0
};
void sub_00000001405A2EB0(void*,int); // 0x00000001405A2EB0
// iblis: differs this unit declares it on its own view of the same types
struct IAllocator_14053D7B0 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
IAllocator_14053D7B0* sub_00000001406DC3E0(); // 0x00000001406DC3E0

void sub_0000000140710190(void*,Element_1406F5AA0*,Element_1406F5AA0*,Element_1406F5AA0*); // 0x0000000140710190
void sub_00000001407100F0(Vector_1406F95D0*,Element_1406F5AA0*,unsigned long long,unsigned long long); // 0x00000001407100F0
// 0x00000001408AE8F0
void sub_00000001408AE8F0(void* pContext)
{
 Context_1408AE8F0* p=(Context_1408AE8F0*)&((Registry_1406F90A0*)pContext)->Assure();
 sub_00000001405A2EB0(p->first,1024);
 Vector_1406F95D0* pEntries=&p->entries;
 if((unsigned long long)(pEntries->pCapacity-pEntries->pBegin)<1024) {
  unsigned long long nSize=pEntries->pEnd-pEntries->pBegin;
  struct Allocator { struct VTable { void* slot0; void* (*Alloc)(Allocator*,unsigned long long,unsigned long long); }* pVTable; };
  Allocator* pAllocator=(Allocator*)sub_00000001406DC3E0();
  auto pfn=pAllocator->pVTable->Alloc;
  Element_1406F5AA0* pNew=(Element_1406F5AA0*)pfn(pAllocator,32768,8);
  sub_0000000140710190(nullptr,pEntries->pBegin,pEntries->pEnd,pNew);
  // non-original: compiler barrier, keeps the original order of the statements around it
  _ReadWriteBarrier();
  sub_00000001407100F0(pEntries,pNew,nSize,1024);
 }
}

