struct Inner_1405A26B0 { void* pData[0xB]; };
struct Record_1408B5EE0 { void* pData; unsigned long long nSize; long long nCapacity; char storage[0xA0]; };
struct Object_1408B5EE0 { char unk0[0x38]; Record_1408B5EE0* pRecords; };
void Payload_1402A5F00(void*,void*); // 0x00000001402A5050
void sub_0000000140088E90(Inner_1405A26B0*,Inner_1405A26B0*); // 0x0000000140088E90
struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// 0x00000001408B5EE0
void sub_00000001408B5EE0(Object_1408B5EE0* pObject,unsigned long long nFirst,unsigned long long nSecond)
{
 Record_1408B5EE0* pFirst=&pObject->pRecords[nFirst];
 Record_1408B5EE0* pSecond=&pObject->pRecords[nSecond];
 Record_1408B5EE0 temporary;
 Payload_1402A5F00(&temporary,pFirst);
 // The established assignment prototype names another inline-capacity specialization; it moves the same prefix.
 sub_0000000140088E90((Inner_1405A26B0*)pFirst,(Inner_1405A26B0*)pSecond);
 sub_0000000140088E90((Inner_1405A26B0*)pSecond,(Inner_1405A26B0*)&temporary);
 if(temporary.nCapacity>=0) { void* pMemory=temporary.pData; sub_0000000140BB4BD0()->Free(pMemory); }
}
