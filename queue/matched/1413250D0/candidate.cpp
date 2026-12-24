extern "C" long _InterlockedExchangeAdd(volatile long*,long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Payload_1413250D0 { virtual void Destroy(int nFlags); };
union Tagged14005F1C0 { unsigned char bHeap:1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct Shared_1413250D0 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void Delete(); volatile long nUses,nWeak;
    unsigned int ReleaseWeak() { unsigned int nCount=(unsigned int)_InterlockedExchangeAdd(&nWeak,-1); if(--nCount==0) Delete(); return nCount; }
    void Release() { if(_InterlockedExchangeAdd(&nUses,-1)==1) { Destroy(); ReleaseWeak(); } }
};
struct Slot_1413250D0 { unsigned long long nTagged; char aInline[32]; Payload_1413250D0* Get() { return (*(unsigned char*)&nTagged&1) ? (Payload_1413250D0*)(nTagged&~1ull) : (Payload_1413250D0*)this; } };
struct String_1413250D0 { char* pData; unsigned long long nSize; long long nCapacity; char aInline[16]; };
struct Object_1413250D0 { char pad000[0x18]; Slot_1413250D0 tSlot18,tSlot40; String_1413250D0 tString68,tString90; Slot_1413250D0 tSlotB8; char padE0[8]; Shared_1413250D0* pShared; };
inline void ClearSlot(Slot_1413250D0* pSlot) { Payload_1413250D0* pObject=pSlot->Get(); if(pObject) { pObject->Destroy(0); sub_000000014005EF70((Tagged14005F1C0*)pSlot); } }
inline void FreeString(String_1413250D0* pString) { if(pString->nCapacity>=0) { void* pData=pString->pData; IAllocator_415AEB00* pAllocator=sub_0000000140B3AC60(); pAllocator->Free(pData); } }
// Releases the shared owner, three callback payloads and two owned strings in reverse member order.
// 0x00000001413250D0
void sub_00000001413250D0(Object_1413250D0* pThis) {
    Shared_1413250D0* pShared=pThis->pShared;
    if(pShared) pShared->Release();
    ClearSlot(&pThis->tSlotB8);
    FreeString(&pThis->tString90);
    FreeString(&pThis->tString68);
    ClearSlot(&pThis->tSlot40);
    ClearSlot(&pThis->tSlot18);
}


