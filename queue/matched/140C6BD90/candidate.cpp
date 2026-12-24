#include <string.h>
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
class IAllocator_1405E7EA0 {public:virtual void vfunc0();virtual void* Alloc(unsigned long long,int);virtual void vfunc2();virtual void vfunc3();virtual void Free(void*);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Event_140C6BD90 {unsigned long long manager,event;void* data;bool flag;};
struct Manager_140C6BD90 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Send(Event_140C6BD90*);};
struct UI;
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct Input_140C6BD90 {void* unknown;const char* text;};
// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_140C6BD90(const char* name){return sub_000000014005FAB0(name+1,(0xcbf29ce484222325ull^(unsigned char)*name)*0x100000001b3ull);}
// Dispatches the close-panel event with optional copied text, then frees its payload.
// 0x0000000140C6BD90
void sub_0000000140C6BD90(Input_140C6BD90* p){auto event=HashName_140C6BD90("ClosePanel");auto manager=HashName_140C6BD90("PanelManager");Event_140C6BD90 message;message.data=nullptr;message.flag=true;message.manager=manager;message.event=event;if(p->text){sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&message),p->text,strlen(p->text)+1);message.flag=true;}// Non-original UI vtable prefix view; canonical UI identity is retained for the shared global.
auto receiver=reinterpret_cast<Manager_140C6BD90*>(g_0000000141E076A8);if(receiver)receiver->Send(&message);if(message.data)reinterpret_cast<IAllocator_1405E7EA0*>((char*)&g_0000000141998D18)->Free(message.data);}
