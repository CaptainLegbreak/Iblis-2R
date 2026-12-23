unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
class IAllocator_1406577E0 {public:virtual void vfunc0();virtual void* Alloc(unsigned long long,int);virtual void vfunc2();virtual void vfunc3();virtual void Free(void*);};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Event_1406551D0 {unsigned long long manager,event;void* data;bool flag;};
struct Manager_1406551D0 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Send(Event_1406551D0*);};
struct UI;
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_1406551D0(const char* name){return sub_00000001400649B0(name+1,(0xcbf29ce484222325ull^(unsigned char)*name)*0x100000001b3ull);}
inline void Send_1406551D0(Event_1406551D0* message){auto receiver=reinterpret_cast<Manager_1406551D0*>(g_0000000141EF6910);if(receiver)receiver->Send(message);if(message->data)reinterpret_cast<IAllocator_1406577E0*>((char*)&g_0000000141A87F18)->Free(message->data);}
// Cancels the movie player, then opens the title screen panel.
// 0x00000001406551D0
void sub_00000001406551D0()
{
    auto cancelEvent=HashName_1406551D0("Cancel");
    auto movieManager=HashName_1406551D0("MoviePlayerMessage");
    Event_1406551D0 cancel;
    cancel.data=nullptr;
    cancel.flag=true;
    cancel.manager=movieManager;
    cancel.event=cancelEvent;
    Send_1406551D0(&cancel);
    auto openEvent=HashName_1406551D0("OpenExclusivePanel");
    auto panelManager=HashName_1406551D0("PanelManager");
    Event_1406551D0 open;
    open.data=nullptr;
    open.flag=true;
    open.manager=panelManager;
    open.event=openEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&open),"TitleScreenPanel",17);
    open.flag=true;
    Send_1406551D0(&open);
}
