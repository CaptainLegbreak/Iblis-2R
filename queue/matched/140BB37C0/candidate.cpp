extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Shared_140BB37C0 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Release(); int n8; long nRefCount; };
struct Object_140BB37C0 { char unk0x00[0x18]; Shared_140BB37C0* pShared; void* pHandle; char aList[8]; };
void sub_0000000140B87CD0(void* pHandle);   // 0x0000000140B87CD0
struct sub_0000000140BB3000_Obj;
void sub_0000000140BB3000(sub_0000000140BB3000_Obj* pThis);   // 0x0000000140BB3000
// 0x0000000140BB37C0
void sub_0000000140BB37C0(Object_140BB37C0* pObject)
{
    sub_0000000140B87CD0(pObject->pHandle);
    sub_0000000140BB3000((sub_0000000140BB3000_Obj*)pObject->aList);
    Shared_140BB37C0* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
        pShared->Release();
}
