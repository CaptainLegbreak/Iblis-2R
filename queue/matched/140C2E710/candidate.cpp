extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Shared_140C2E710 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Release(); int n8; long nRefCount; };
struct Object_140C2E710 { char unk0x00[0x18]; Shared_140C2E710* pShared; void* pHandle; char aList[8]; };
void sub_0000000140C028C0(void* pHandle);   // 0x0000000140C028C0
struct sub_0000000140C2DEF0_Obj;
void sub_0000000140C2DEF0(sub_0000000140C2DEF0_Obj* pThis);   // 0x0000000140C2DEF0
// 0x0000000140C2E710
void sub_0000000140C2E710(Object_140C2E710* pObject)
{
    sub_0000000140C028C0(pObject->pHandle);
    sub_0000000140C2DEF0((sub_0000000140C2DEF0_Obj*)pObject->aList);
    Shared_140C2E710* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
        pShared->Release();
}
