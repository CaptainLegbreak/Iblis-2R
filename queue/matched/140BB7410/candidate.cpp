char* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct State_140BB7410 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual unsigned char IsActive(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Added0(); virtual void Stop(); };
struct Service_140BB7410 { char unk0x00[0x18]; State_140BB7410 tState; };
struct Object_140BB7410 { void* p0; int nState; };
// 0x0000000140BB7410
void sub_0000000140BB7410(Object_140BB7410* pObject)
{
    Service_140BB7410* pService = (Service_140BB7410*)(sub_0000000140B8B7B0() + 0x5085A0);
    if (pService->tState.IsActive() & 1)
        pService->tState.Stop();
    pObject->nState = 3;
}
