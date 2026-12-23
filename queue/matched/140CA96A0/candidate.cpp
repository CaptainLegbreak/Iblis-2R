#include <string.h>
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
class IAllocator_1406577E0 {public:virtual void vfunc0();virtual void* Alloc(unsigned long long,int);virtual void vfunc2();virtual void vfunc3();virtual void Free(void*);};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_CA9EE0
{
    char* data;
    unsigned long long size, capacity;
    char storage[50];
};
struct Owner_CA9EE0;
String_CA9EE0* sub_0000000140CA9EE0(Owner_CA9EE0* owner, String_CA9EE0* result, int index); // 0x0000000140CA9EE0
struct Event_140CA96A0 {unsigned long long manager,event;void* data;bool flag;};
struct Manager_140CA96A0 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Send(Event_140CA96A0*);};
struct UI;
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct Panel_140CA96A0
{
    char pad000[0x1A8];
    int nState;   // 0x1A8
};
// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_140CA96A0(const char* name){return sub_00000001400649B0(name+1,(0xcbf29ce484222325ull^(unsigned char)*name)*0x100000001b3ull);}
// Sends ClosePanel to the PanelManager with this panel's name, then marks the panel closed.
// 0x0000000140CA96A0
void sub_0000000140CA96A0(Panel_140CA96A0* pPanel)
{
    if (pPanel->nState != 3)
    {
        auto event = HashName_140CA96A0("ClosePanel");
        auto manager = HashName_140CA96A0("PanelManager");
        Event_140CA96A0 message;
        message.data = nullptr;
        message.flag = true;
        message.manager = manager;
        message.event = event;
        String_CA9EE0 name;
        const char* text = sub_0000000140CA9EE0((Owner_CA9EE0*)pPanel, &name, pPanel->nState)->data;
        if (text)
        {
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&message), text, strlen(text) + 1);
            message.flag = true;
        }
        auto receiver = reinterpret_cast<Manager_140CA96A0*>(g_0000000141EF6910);
        if (receiver)
            receiver->Send(&message);
        if (!(name.capacity & 0x8000000000000000ull))
        {
            char* pOld = name.data;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        if (message.data)
            reinterpret_cast<IAllocator_1406577E0*>((char*)&g_0000000141A87F18)->Free(message.data);
    }
    pPanel->nState = 3;
}
