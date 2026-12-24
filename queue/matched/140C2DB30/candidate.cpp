#include <string.h>
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
class IAllocator_1405E7EA0 {public:virtual void vfunc0();virtual void* Alloc(unsigned long long,int);virtual void vfunc2();virtual void vfunc3();virtual void Free(void*);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_CA9EE0
{
    char* data;
    unsigned long long size, capacity;
    char storage[50];
};
struct Owner_CA9EE0;
String_CA9EE0* sub_0000000140C2E360(Owner_CA9EE0* owner, String_CA9EE0* result, int index); // 0x0000000140C2E360
struct Event_140C2DB30 {unsigned long long manager,event;void* data;bool flag;};
struct Manager_140C2DB30 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Send(Event_140C2DB30*);};
struct UI;
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct Panel_140C2DB30
{
    char pad000[0x1A0];
    int nState;   // 0x1A8
};
// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_140C2DB30(const char* name){return sub_000000014005FAB0(name+1,(0xcbf29ce484222325ull^(unsigned char)*name)*0x100000001b3ull);}
// Sends ClosePanel to the PanelManager with this panel's name, then marks the panel closed.
// 0x0000000140C2DB30
void sub_0000000140C2DB30(Panel_140C2DB30* pPanel)
{
    if (pPanel->nState != 3)
    {
        auto event = HashName_140C2DB30("ClosePanel");
        auto manager = HashName_140C2DB30("PanelManager");
        Event_140C2DB30 message;
        message.data = nullptr;
        message.flag = true;
        message.manager = manager;
        message.event = event;
        String_CA9EE0 name;
        const char* text = sub_0000000140C2E360((Owner_CA9EE0*)pPanel, &name, pPanel->nState)->data;
        if (text)
        {
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&message), text, strlen(text) + 1);
            message.flag = true;
        }
        auto receiver = reinterpret_cast<Manager_140C2DB30*>(g_0000000141E076A8);
        if (receiver)
            receiver->Send(&message);
        if (!(name.capacity & 0x8000000000000000ull))
        {
            char* pOld = name.data;
            sub_0000000140B3AC60()->Free(pOld);
        }
        if (message.data)
            reinterpret_cast<IAllocator_1405E7EA0*>((char*)&g_0000000141998D18)->Free(message.data);
    }
    pPanel->nState = 3;
}
