// Handles a reply: under the lock hands its two settings to the service, tells the listeners, then runs the pending
// completion callback once (moved out first, so the slot is empty while it runs) with the reply's status.
struct CRITICAL_SECTION_1410EC3D0 { char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1410EC3D0* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1410EC3D0* lpCriticalSection);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// The settings sub-message and the reply (protobuf; a missing sub-message reads as the default instance's).
struct Settings_1410EC3D0
{
    char unk0x00[0x18];
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20

    void* first() const;
    void* second() const;

    static Settings_1410EC3D0* default_instance_;   // 0x0000000141E0F938
    // iblis: differs this unit reads the default instance's two fields, so it needs the message type
};
inline void* Settings_1410EC3D0::first() const { return pFirst ? pFirst : default_instance_->pFirst; }
inline void* Settings_1410EC3D0::second() const { return pSecond ? pSecond : default_instance_->pSecond; }

struct Reply_1410EC3D0
{
    char unk0x00[0x18];
    Settings_1410EC3D0* pSettings;          // 0x18
    char unk0x20[8];
    int nStatus;                            // 0x28

    const Settings_1410EC3D0& settings() const;

    static Reply_1410EC3D0* default_instance_;   // 0x0000000141E0FB48
    // iblis: differs this unit reads the default instance's sub-message, so it needs the message type
};
inline const Settings_1410EC3D0& Reply_1410EC3D0::settings() const { const Settings_1410EC3D0* p = pSettings; return p != nullptr ? *p : *default_instance_->pSettings; }

void sub_0000000141134A70(void* pService, void* pFirst, void* pSecond);   // 0x0000000141134A70

struct Argument_1410EC550;
struct Event_1410EC550
{
    void Broadcast(Argument_1410EC550& tA);   // 0x00000001410EC550
};

struct Status_1410EC3D0
{
    int nValue;

    Status_1410EC3D0(int n) : nValue(n) {}
};

struct Callable_1410EC3D0
{
    virtual void Destroy(int nFlags);
    virtual void Call(Status_1410EC3D0& tStatus, const Settings_1410EC3D0& tSettings);
};

struct Function_1410EC3D0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    Function_1410EC3D0() { tTagged.nValue = 1; }
    Function_1410EC3D0(Function_1410EC3D0&& o)
    {
        tTagged.nValue = 1;
        sub_000000014008F8C0(&tTagged.nValue, &o.tTagged.nValue);
    }
    ~Function_1410EC3D0() { Clear(); }

    Callable_1410EC3D0* Get() { return (*(const unsigned char*)&tTagged.nValue & 1) ? (Callable_1410EC3D0*)(tTagged.nValue & ~1ull) : (Callable_1410EC3D0*)this; }
    explicit operator bool() { return Get() != nullptr; }
    void Clear()
    {
        Callable_1410EC3D0* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
    void operator()(Status_1410EC3D0 tStatus, const Settings_1410EC3D0& tSettings) { Get()->Call(tStatus, tSettings); }
};

struct Session_1410EC3D0
{
    char unk0x00[0x28];
    void* pService;                         // 0x28
    CRITICAL_SECTION_1410EC3D0 tLock;       // 0x30
    char unk0x58[0x50];
    Event_1410EC550 tOnReply;               // 0xA8
    char unk0xA9[0x77];
    Function_1410EC3D0 tPending;            // 0x120

    void OnReply(const Reply_1410EC3D0& tReply);
};

// 0x00000001410EC3D0
void Session_1410EC3D0::OnReply(const Reply_1410EC3D0& tReply)
{
    EnterCriticalSection(&tLock);
    sub_0000000141134A70(pService, tReply.settings().first(), tReply.settings().second());
    LeaveCriticalSection(&tLock);
    Event_1410EC550* pEvent = &tOnReply;
    pEvent->Broadcast((Argument_1410EC550&)tReply.settings());
    if (tPending)
    {
        Function_1410EC3D0 tCall((Function_1410EC3D0&&)tPending);
        tPending.Clear();
        tCall(tReply.nStatus, tReply.settings());
    }
}
