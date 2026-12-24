unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
class IAllocator_1405E7EA0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long, int);
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Free(void*);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// A UI event: who it is for, what it is, and data that goes with it.
struct Event_140CB1860
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bEnabled;                          // 0x18
};
struct Manager_140CB1860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CB1860*);
};
struct UI;
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct Kind_140476A80
{
    char aData[0xA8];
};
unsigned int sub_0000000140476A80(Kind_140476A80* pKind);   // 0x0000000140476A80
extern int g_0000000141CF2414;   // 0x0000000141CF2414
extern Kind_140476A80 g_0000000141D3AA98[];   // 0x0000000141D3AA98
void sub_00000001405E59C0();   // 0x00000001405E59C0
// iblis: differs its argument is not read, and this caller passes none

// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_140CB1860(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}
inline void Send_140CB1860(Event_140CB1860* pEvent)
{
    Manager_140CB1860* pManager = reinterpret_cast<Manager_140CB1860*>(g_0000000141E076A8);
    if (pManager)
        pManager->Send(pEvent);
    if (pEvent->pData)
        reinterpret_cast<IAllocator_1405E7EA0*>((char*)&g_0000000141998D18)->Free(pEvent->pData);
}
// Tells the panel manager to open or unload a panel.
__forceinline void SendPanel_140CB1860(const char* szEvent, const char* szPanel, unsigned long long nSize)
{
    const unsigned long long nEvent = HashName_140CB1860(szEvent);
    const unsigned long long nManager = HashName_140CB1860("PanelManager");
    Event_140CB1860 tEvent;
    tEvent.pData = nullptr;
    tEvent.bEnabled = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nSize);
    tEvent.bEnabled = true;
    Send_140CB1860(&tEvent);
}

// Stops the movie and leaves the title screen: for the Korean version to its notice, otherwise straight on.
// 0x0000000140CB1860
void sub_0000000140CB1860()
{
    const unsigned long long nEvent = HashName_140CB1860("Cancel");
    const unsigned long long nManager = HashName_140CB1860("MoviePlayerMessage");
    Event_140CB1860 tCancel;
    tCancel.pData = nullptr;
    tCancel.bEnabled = true;
    tCancel.nManager = nManager;
    tCancel.nEvent = nEvent;
    Send_140CB1860(&tCancel);
    SendPanel_140CB1860("UnloadPanel", "TitleScreenPanel", 17);
    if (sub_0000000140476A80(&g_0000000141D3AA98[(unsigned int)g_0000000141CF2414]) == 4)
        SendPanel_140CB1860("OpenPanel", "KoreaComplianceSplashPanel", 27);
    else
        sub_00000001405E59C0();
}
