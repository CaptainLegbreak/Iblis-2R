unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
void sub_000000014047A970(void*,const bool*); // 0x000000014047A970
struct Event_140479D10 { unsigned long long nName,nAction; void* pHolder; bool bValid; };
struct UI { struct VTable { void* slots[4]; void (*Emit)(UI*,Event_140479D10*); }* pVTable; };
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
// 0x0000000140479D10
void sub_0000000140479D10(void* pThis,const bool* pChanged)
{
 if(!*pChanged) return;
 sub_000000014047A970(pThis,pChanged);
 // non-original: hashes continue after the known first characters L and C, as the retail calls do.
 unsigned long long nName=sub_000000014005FAB0("obby",0xAF64014C86022B6BULL);
 unsigned long long nAction=sub_000000014005FAB0("haractersInfoReceived",0xAF63FE4C86022652ULL);
 UI* pUI=g_0000000141E076A8;
 Event_140479D10 tEvent; tEvent.nName=nName; tEvent.pHolder=nullptr; tEvent.bValid=true; tEvent.nAction=nAction;
 if(pUI) {
  pUI->pVTable->Emit(pUI,&tEvent);
  if(tEvent.pHolder) ((IAllocator_415AEB00*)((char*)&g_0000000141998D18))->Free(tEvent.pHolder);
 }
}

