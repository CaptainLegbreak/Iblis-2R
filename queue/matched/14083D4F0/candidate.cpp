extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Element_140685E70 { char _unk0x00[0x20]; };
struct Vector_1406899A0 { Element_140685E70* pBegin; Element_140685E70* pEnd; Element_140685E70* pCapacity; };
struct Context_14083D4F0 { char unk0[0x20]; char first[0x18]; Vector_1406899A0 entries; };
struct Pool_140689470;
struct Registry_140689470
{
    Pool_140689470& Assure();   // 0x0000000140689470
};
void sub_0000000140534580(void*,int); // 0x0000000140534580
// iblis: differs this unit declares it on its own view of the same types
struct Registry_14066C7B0 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

void sub_00000001406A0490(void*,Element_140685E70*,Element_140685E70*,Element_140685E70*); // 0x00000001406A0490
void sub_00000001406A03F0(Vector_1406899A0*,Element_140685E70*,unsigned long long,unsigned long long); // 0x00000001406A03F0
// 0x000000014083D4F0
void sub_000000014083D4F0(void* pContext)
{
 Context_14083D4F0* p=(Context_14083D4F0*)&((Registry_140689470*)pContext)->Assure();
 sub_0000000140534580(p->first,1024);
 Vector_1406899A0* pEntries=&p->entries;
 if((unsigned long long)(pEntries->pCapacity-pEntries->pBegin)<1024) {
  unsigned long long nSize=pEntries->pEnd-pEntries->pBegin;
  struct Allocator { struct VTable { void* slot0; void* (*Alloc)(Allocator*,unsigned long long,unsigned long long); }* pVTable; };
  Allocator* pAllocator=(Allocator*)sub_000000014066C7B0();
  auto pfn=pAllocator->pVTable->Alloc;
  Element_140685E70* pNew=(Element_140685E70*)pfn(pAllocator,32768,8);
  sub_00000001406A0490(nullptr,pEntries->pBegin,pEntries->pEnd,pNew);
  // non-original: compiler barrier, keeps the original order of the statements around it
  _ReadWriteBarrier();
  sub_00000001406A03F0(pEntries,pNew,nSize,1024);
 }
}

