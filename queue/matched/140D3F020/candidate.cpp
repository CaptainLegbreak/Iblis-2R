void sub_0000000140675870(); // 0x0000000140675870
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct UI;
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct Packet{unsigned long long target,action;void* data;bool enabled;};
struct UIVTable{void* slots[4];void(*Send)(UI*,Packet*);};
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
// non-original: explicit folded first FNV byte preserves original OpenPanel/PanelManager identity and observed opaque hash calls.
// 0x0000000140D3F020
void sub_0000000140D3F020(){sub_0000000140675870();auto open=sub_00000001400649B0("penPanel",0xAF64024C86022D1Eull);auto panel=sub_00000001400649B0("anelManager",0xAF640D4C86023FCFull);Packet packet;packet.data=nullptr;packet.enabled=true;packet.target=panel;packet.action=open;sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&packet),"MoviePlayerPanel",17);packet.enabled=true;auto ui=g_0000000141EF6910;if(ui)(*reinterpret_cast<UIVTable**>(ui))->Send(ui,&packet);if(packet.data)reinterpret_cast<Allocator*>((char*)&g_0000000141A87F18)->Free(packet.data);}

