unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x1400649B0
struct Widget_689120{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual void Slot8();virtual void Slot9();virtual void Slot10();virtual void Slot11();virtual void SetRatio(float,bool);};
struct Owner_689120{char pad0[0x30];Widget_689120*parent;char pad38[0x590];bool mode;char pad5c9[3];float measured;char pad5d0[8];const char*name;char pad5e0[32];Widget_689120*cached;};
struct Target_0000000140CFA0E0;struct Component_0000000140CFA0E0;
Target_0000000140CFA0E0*sub_0000000140689120(Component_0000000140CFA0E0*); // 0x140689120
struct ScrollController_1406B6360;
void sub_00000001406B6580(ScrollController_1406B6360* pThis, float fRatio, bool bFlag);   // 0x00000001406B6580
struct Owner_688CF0:Owner_689120{char gap608[0x88];ScrollController_1406B6360*scroll;};
struct Event_688CF0{unsigned long long name,action;void*holder;bool valid;};struct UI{struct VTable{void*slots[4];void(*Emit)(UI*,Event_688CF0*);}*table;};
extern UI*g_0000000141EF6910; // 0x141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
// non-original: inferred widget virtualslot60, expanded knownOwner689120 layout and actual event interface view.
// 0x140688CF0
void sub_0000000140688CF0(Owner_688CF0*p,float ratio,bool manual){auto widget=reinterpret_cast<Widget_689120*>(sub_0000000140689120(reinterpret_cast<Component_0000000140CFA0E0*>(p)));if(widget){p->measured=ratio;widget->SetRatio(ratio,p->mode);sub_00000001406B6580(p->scroll, p->measured, manual);if(manual){auto action=sub_00000001400649B0("ManualScrollInput"+1,0xaf64004c860229b8ull);auto name=sub_00000001400649B0("ScrollController"+1,0xaf640e4c86024182ull);UI*ui=g_0000000141EF6910;Event_688CF0 event;event.holder=0;event.valid=true;event.name=name;event.action=action;if(ui){ui->table->Emit(ui,&event);if(event.holder)reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18)->Free(event.holder);}}}}


