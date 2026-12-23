struct String_140088E90 { 
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
void* pData[0xB]; };
struct Record_1408B5EE0 { void* pData; unsigned long long nSize; long long nCapacity; char storage[0xA0]; };
struct Object_1408B5EE0 { char unk0[0x38]; Record_1408B5EE0* pRecords; };
void String_1402A5050(void*,void*); // 0x00000001402A5050
struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// 0x00000001408B5EE0
void sub_00000001408B5EE0(Object_1408B5EE0* pObject,unsigned long long nFirst,unsigned long long nSecond)
{
 Record_1408B5EE0* pFirst=&pObject->pRecords[nFirst];
 Record_1408B5EE0* pSecond=&pObject->pRecords[nSecond];
 Record_1408B5EE0 temporary;
 String_1402A5050(&temporary,pFirst);
 // The established assignment prototype names another inline-capacity specialization; it moves the same prefix.
 ((String_140088E90*)pFirst)->MoveFrom(*(String_140088E90*)((String_140088E90*)pSecond));
 ((String_140088E90*)pSecond)->MoveFrom(*(String_140088E90*)((String_140088E90*)&temporary));
 if(temporary.nCapacity>=0) { void* pMemory=temporary.pData; sub_0000000140BB4BD0()->Free(pMemory); }
}
