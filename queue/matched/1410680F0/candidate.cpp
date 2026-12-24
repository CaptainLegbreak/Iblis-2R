// Handles a reply: under the lock hands its two settings to the service, tells the listeners, then runs the pending
// completion callback once (moved out first, so the slot is empty while it runs) with the reply's status.
struct CRITICAL_SECTION_1410680F0 { char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1410680F0* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1410680F0* lpCriticalSection);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// The settings sub-message and the reply (protobuf; a missing sub-message reads as the default instance's).
struct Settings_1410680F0
{
    char unk0x00[0x18];
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20

    void* first() const;
    void* second() const;

    static Settings_1410680F0* default_instance_;   // 0x0000000141D20718
    // iblis: differs this unit reads the default instance's two fields, so it needs the message type
};
inline void* Settings_1410680F0::first() const { return pFirst ? pFirst : default_instance_->pFirst; }
inline void* Settings_1410680F0::second() const { return pSecond ? pSecond : default_instance_->pSecond; }

struct Reply_1410680F0
{
    char unk0x00[0x18];
    Settings_1410680F0* pSettings;          // 0x18
    char unk0x20[8];
    int nStatus;                            // 0x28

    const Settings_1410680F0& settings() const;

    static Reply_1410680F0* default_instance_;   // 0x0000000141D20928
    // iblis: differs this unit reads the default instance's sub-message, so it needs the message type
};
inline const Settings_1410680F0& Reply_1410680F0::settings() const { const Settings_1410680F0* p = pSettings; return p != nullptr ? *p : *default_instance_->pSettings; }

void sub_00000001410B0430(void* pService, void* pFirst, void* pSecond);   // 0x00000001410B0430

struct Argument_141068270;
struct Event_141068270
{
    void Broadcast(Argument_141068270& tA);   // 0x0000000141068270
};

struct Status_1410680F0
{
    int nValue;

    Status_1410680F0(int n) : nValue(n) {}
};

struct Callable_1410680F0
{
    virtual void Destroy(int nFlags);
    virtual void Call(Status_1410680F0& tStatus, const Settings_1410680F0& tSettings);
};

struct Function_1410680F0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    Function_1410680F0() { tTagged.nValue = 1; }
    Function_1410680F0(Function_1410680F0&& o)
    {
        tTagged.nValue = 1;
        sub_000000014007FF80(&tTagged.nValue, &o.tTagged.nValue);
    }
    ~Function_1410680F0() { Clear(); }

    Callable_1410680F0* Get() { return (*(const unsigned char*)&tTagged.nValue & 1) ? (Callable_1410680F0*)(tTagged.nValue & ~1ull) : (Callable_1410680F0*)this; }
    explicit operator bool() { return Get() != nullptr; }
    void Clear()
    {
        Callable_1410680F0* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
    void operator()(Status_1410680F0 tStatus, const Settings_1410680F0& tSettings) { Get()->Call(tStatus, tSettings); }
};

struct Session_1410680F0
{
    char unk0x00[0x28];
    void* pService;                         // 0x28
    CRITICAL_SECTION_1410680F0 tLock;       // 0x30
    char unk0x58[0x50];
    Event_141068270 tOnReply;               // 0xA8
    char unk0xA9[0x77];
    Function_1410680F0 tPending;            // 0x120

    void OnReply(const Reply_1410680F0& tReply);
};

// 0x00000001410680F0
void Session_1410680F0::OnReply(const Reply_1410680F0& tReply)
{
    EnterCriticalSection(&tLock);
    sub_00000001410B0430(pService, tReply.settings().first(), tReply.settings().second());
    LeaveCriticalSection(&tLock);
    Event_141068270* pEvent = &tOnReply;
    pEvent->Broadcast((Argument_141068270&)tReply.settings());
    if (tPending)
    {
        Function_1410680F0 tCall((Function_1410680F0&&)tPending);
        tPending.Clear();
        tCall(tReply.nStatus, tReply.settings());
    }
}
