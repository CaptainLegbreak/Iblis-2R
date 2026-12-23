unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
void sub_00000001404C68F0(void*,const bool*); // 0x00000001404C68F0
struct Event_1404C5C90 { unsigned long long nName,nAction; void* pHolder; bool bValid; };
struct UI { struct VTable { void* slots[4]; void (*Emit)(UI*,Event_1404C5C90*); }* pVTable; };
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
// 0x00000001404C5C90
void sub_00000001404C5C90(void* pThis,const bool* pChanged)
{
 if(!*pChanged) return;
 sub_00000001404C68F0(pThis,pChanged);
 // non-original: hashes continue after the known first characters L and C, as the retail calls do.
 unsigned long long nName=sub_00000001400649B0("obby",0xAF64014C86022B6BULL);
 unsigned long long nAction=sub_00000001400649B0("haractersInfoReceived",0xAF63FE4C86022652ULL);
 UI* pUI=g_0000000141EF6910;
 Event_1404C5C90 tEvent; tEvent.nName=nName; tEvent.pHolder=nullptr; tEvent.bValid=true; tEvent.nAction=nAction;
 if(pUI) {
  pUI->pVTable->Emit(pUI,&tEvent);
  if(tEvent.pHolder) ((IAllocator_415AEB00*)((char*)&g_0000000141A87F18))->Free(tEvent.pHolder);
 }
}

