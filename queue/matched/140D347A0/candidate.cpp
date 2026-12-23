unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
class IAllocator_1406577E0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long, int);
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Free(void*);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// A UI event: who it is for, what it is, and data that goes with it.
struct Event_140D347A0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bEnabled;                          // 0x18
};
struct Manager_140D347A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D347A0*);
};
struct UI;
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct Kind_1404C2950
{
    char aData[0xA8];
};
unsigned int sub_00000001404C2950(Kind_1404C2950* pKind);   // 0x00000001404C2950
extern int g_0000000141DE1624;   // 0x0000000141DE1624
extern Kind_1404C2950 g_0000000141E29D18[];   // 0x0000000141E29D18
void sub_00000001406552F0();   // 0x00000001406552F0
// iblis: differs its argument is not read, and this caller passes none

// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_140D347A0(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}
inline void Send_140D347A0(Event_140D347A0* pEvent)
{
    Manager_140D347A0* pManager = reinterpret_cast<Manager_140D347A0*>(g_0000000141EF6910);
    if (pManager)
        pManager->Send(pEvent);
    if (pEvent->pData)
        reinterpret_cast<IAllocator_1406577E0*>((char*)&g_0000000141A87F18)->Free(pEvent->pData);
}
// Tells the panel manager to open or unload a panel.
__forceinline void SendPanel_140D347A0(const char* szEvent, const char* szPanel, unsigned long long nSize)
{
    const unsigned long long nEvent = HashName_140D347A0(szEvent);
    const unsigned long long nManager = HashName_140D347A0("PanelManager");
    Event_140D347A0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bEnabled = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
    tEvent.bEnabled = true;
    Send_140D347A0(&tEvent);
}

// Stops the movie and leaves the title screen: for the Korean version to its notice, otherwise straight on.
// 0x0000000140D347A0
void sub_0000000140D347A0()
{
    const unsigned long long nEvent = HashName_140D347A0("Cancel");
    const unsigned long long nManager = HashName_140D347A0("MoviePlayerMessage");
    Event_140D347A0 tCancel;
    tCancel.pData = nullptr;
    tCancel.bEnabled = true;
    tCancel.nManager = nManager;
    tCancel.nEvent = nEvent;
    Send_140D347A0(&tCancel);
    SendPanel_140D347A0("UnloadPanel", "TitleScreenPanel", 17);
    if (sub_00000001404C2950(&g_0000000141E29D18[(unsigned int)g_0000000141DE1624]) == 4)
        SendPanel_140D347A0("OpenPanel", "KoreaComplianceSplashPanel", 27);
    else
        sub_00000001406552F0();
}
