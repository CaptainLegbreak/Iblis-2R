void sub_0000000140605FC0(); // 0x0000000140605FC0
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct UI;
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct Packet{unsigned long long target,action;void* data;bool enabled;};
struct UIVTable{void* slots[4];void(*Send)(UI*,Packet*);};
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
// non-original: explicit folded first FNV byte preserves original OpenPanel/PanelManager identity and observed opaque hash calls.
// 0x0000000140CBBC10
void sub_0000000140CBBC10(){sub_0000000140605FC0();auto open=sub_000000014005FAB0("penPanel",0xAF64024C86022D1Eull);auto panel=sub_000000014005FAB0("anelManager",0xAF640D4C86023FCFull);Packet packet;packet.data=nullptr;packet.enabled=true;packet.target=panel;packet.action=open;sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&packet),"MoviePlayerPanel",17);packet.enabled=true;auto ui=g_0000000141E076A8;if(ui)(*reinterpret_cast<UIVTable**>(ui))->Send(ui,&packet);if(packet.data)reinterpret_cast<Allocator*>((char*)&g_0000000141998D18)->Free(packet.data);}

