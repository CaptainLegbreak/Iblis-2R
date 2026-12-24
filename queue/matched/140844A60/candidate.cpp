struct String_14007A040 { 
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
void* pData[0xB]; };
struct Record_140844A60 { void* pData; unsigned long long nSize; long long nCapacity; char storage[0xA0]; };
struct Object_140844A60 { char unk0[0x38]; Record_140844A60* pRecords; };
void String_14025D300(void*,void*); // 0x000000014025D300
struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// 0x0000000140844A60
void sub_0000000140844A60(Object_140844A60* pObject,unsigned long long nFirst,unsigned long long nSecond)
{
 Record_140844A60* pFirst=&pObject->pRecords[nFirst];
 Record_140844A60* pSecond=&pObject->pRecords[nSecond];
 Record_140844A60 temporary;
 String_14025D300(&temporary,pFirst);
 // The established assignment prototype names another inline-capacity specialization; it moves the same prefix.
 ((String_14007A040*)pFirst)->MoveFrom(*(String_14007A040*)((String_14007A040*)pSecond));
 ((String_14007A040*)pSecond)->MoveFrom(*(String_14007A040*)((String_14007A040*)&temporary));
 if(temporary.nCapacity>=0) { void* pMemory=temporary.pData; sub_0000000140B3AC60()->Free(pMemory); }
}
