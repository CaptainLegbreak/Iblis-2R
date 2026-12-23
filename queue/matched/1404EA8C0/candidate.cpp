extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
class IAllocator_1406577E0 {public:virtual void vfunc0();virtual void* Alloc(unsigned long long,int);virtual void vfunc2();virtual void vfunc3();virtual void Free(void*);};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Event_1404EA8C0 {unsigned long long manager,event;void* data;bool flag;};
struct Manager_1404EA8C0 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Send(Event_1404EA8C0*);};
struct UI;
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct Input_1404EA8C0 {void* unknown;const char* text;};
void sub_00000001406681E0(void* p); // 0x00000001406681e0
// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_1404EA8C0(const char* name){return sub_00000001400649B0(name+1,(0xcbf29ce484222325ull^(unsigned char)*name)*0x100000001b3ull);}
// Dispatches the close-panel event with optional copied text, then frees its payload.
// 0x00000001404EA8C0
void sub_00000001404EA8C0(Input_1404EA8C0* p){sub_00000001406681E0((char*)p + 0x360);auto event=HashName_1404EA8C0("ClosePanel");auto manager=HashName_1404EA8C0("PanelManager");Event_1404EA8C0 message;message.data=nullptr;message.flag=true;message.manager=manager;message.event=event;if(p->text){sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&message),p->text,strlen(p->text)+1);message.flag=true;}// Non-original UI vtable prefix view; canonical UI identity is retained for the shared global.
auto receiver=reinterpret_cast<Manager_1404EA8C0*>(g_0000000141EF6910);if(receiver)receiver->Send(&message);if(message.data)reinterpret_cast<IAllocator_1406577E0*>((char*)&g_0000000141A87F18)->Free(message.data);}
