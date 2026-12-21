char* sub_0000000140C062C0();   // 0x0000000140C062C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct State_140C32380 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual unsigned char IsActive(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Stop(); };
struct Service_140C32380 { char unk0x00[0x18]; State_140C32380 tState; };
struct Object_140C32380 { void* p0; int nState; };
// 0x0000000140C32380
void sub_0000000140C32380(Object_140C32380* pObject)
{
    Service_140C32380* pService = (Service_140C32380*)(sub_0000000140C062C0() + 0x5085A0);
    if (pService->tState.IsActive() & 1)
        pService->tState.Stop();
    pObject->nState = 3;
}
