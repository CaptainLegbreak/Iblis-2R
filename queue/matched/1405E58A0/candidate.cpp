unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
class IAllocator_1405E7EA0 {public:virtual void vfunc0();virtual void* Alloc(unsigned long long,int);virtual void vfunc2();virtual void vfunc3();virtual void Free(void*);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Event_1405E58A0 {unsigned long long manager,event;void* data;bool flag;};
struct Manager_1405E58A0 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Send(Event_1405E58A0*);};
struct UI;
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_1405E58A0(const char* name){return sub_000000014005FAB0(name+1,(0xcbf29ce484222325ull^(unsigned char)*name)*0x100000001b3ull);}
inline void Send_1405E58A0(Event_1405E58A0* message){auto receiver=reinterpret_cast<Manager_1405E58A0*>(g_0000000141E076A8);if(receiver)receiver->Send(message);if(message->data)reinterpret_cast<IAllocator_1405E7EA0*>((char*)&g_0000000141998D18)->Free(message->data);}
// Cancels the movie player, then opens the title screen panel.
// 0x00000001405E58A0
void sub_00000001405E58A0()
{
    auto cancelEvent=HashName_1405E58A0("Cancel");
    auto movieManager=HashName_1405E58A0("MoviePlayerMessage");
    Event_1405E58A0 cancel;
    cancel.data=nullptr;
    cancel.flag=true;
    cancel.manager=movieManager;
    cancel.event=cancelEvent;
    Send_1405E58A0(&cancel);
    auto openEvent=HashName_1405E58A0("OpenExclusivePanel");
    auto panelManager=HashName_1405E58A0("PanelManager");
    Event_1405E58A0 open;
    open.data=nullptr;
    open.flag=true;
    open.manager=panelManager;
    open.event=openEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&open),"TitleScreenPanel",17);
    open.flag=true;
    Send_1405E58A0(&open);
}
