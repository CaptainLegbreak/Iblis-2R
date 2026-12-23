// Handles a reply: when it went well hands its two settings to the service under the lock, then runs the pending
// completion callback once (moved out first, so the slot is empty while it runs) and tells the listeners.
struct CRITICAL_SECTION_1410EC1E0 { char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1410EC1E0* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1410EC1E0* lpCriticalSection);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// The settings sub-message and the reply (protobuf; a missing sub-message reads as the default instance's).
struct Settings_1410EC1E0
{
    char unk0x00[0x18];
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20

    void* first() const;
    void* second() const;

    static Settings_1410EC1E0* default_instance_;   // 0x0000000141E0F938
    // iblis: differs this unit reads the default instance's two fields, so it needs the message type
};
inline void* Settings_1410EC1E0::first() const { return pFirst ? pFirst : default_instance_->pFirst; }
inline void* Settings_1410EC1E0::second() const { return pSecond ? pSecond : default_instance_->pSecond; }

struct Reply_1410EC1E0
{
    char unk0x00[0x18];
    Settings_1410EC1E0* pSettings;          // 0x18
    char unk0x20[0x10];
    void* pReason;                          // 0x30
    int nStatus;                            // 0x38

    const Settings_1410EC1E0& settings() const;

    static Reply_1410EC1E0* default_instance_;   // 0x0000000141E0FB50
    // iblis: differs this unit reads the default instance's sub-message, so it needs the message type
};
inline const Settings_1410EC1E0& Reply_1410EC1E0::settings() const { const Settings_1410EC1E0* p = pSettings; return p != nullptr ? *p : *default_instance_->pSettings; }

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct String_1410EC1E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1410EC1E0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    ~String_1410EC1E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Service_1411347C0
{
    void Set(void* pFirst, void* pSecond, const String_1410EC1E0& tReason);   // 0x00000001411347C0
};

struct Argument_1410EC780;
struct Event_1410EC780
{
    void Broadcast(int nA, Argument_1410EC780& tB, Argument_1410EC780& tC);   // 0x00000001410EC780
};

struct Status_1410EC1E0
{
    int nValue;

    Status_1410EC1E0(int n) : nValue(n) {}
};

struct Callable_1410EC1E0
{
    virtual void Destroy(int nFlags);
    virtual void Call(Status_1410EC1E0& tStatus, const Settings_1410EC1E0& tSettings);
};

struct Function_1410EC1E0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    Function_1410EC1E0() { tTagged.nValue = 1; }
    Function_1410EC1E0(Function_1410EC1E0&& o)
    {
        tTagged.nValue = 1;
        sub_000000014008F8C0(&tTagged.nValue, &o.tTagged.nValue);
    }
    ~Function_1410EC1E0() { Clear(); }

    Callable_1410EC1E0* Get() { return (*(const unsigned char*)&tTagged.nValue & 1) ? (Callable_1410EC1E0*)(tTagged.nValue & ~1ull) : (Callable_1410EC1E0*)this; }
    explicit operator bool() { return Get() != nullptr; }
    void Clear()
    {
        Callable_1410EC1E0* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
    void operator()(Status_1410EC1E0 tStatus, const Settings_1410EC1E0& tSettings) { Get()->Call(tStatus, tSettings); }
};

struct Session_1410EC1E0
{
    char unk0x00[0x28];
    Service_1411347C0* pService;                         // 0x28
    CRITICAL_SECTION_1410EC1E0 tLock;       // 0x30
    Event_1410EC780 tOnReply;               // 0x58
    char unk0x59[0x9F];
    Function_1410EC1E0 tPending;            // 0xF8

    void OnReply(const Reply_1410EC1E0& tReply);
};

// 0x00000001410EC1E0
void Session_1410EC1E0::OnReply(const Reply_1410EC1E0& tReply)
{
    if (tReply.nStatus == 0)
    {
        EnterCriticalSection(&tLock);
        Service_1411347C0* pTarget = pService;
        pTarget->Set(tReply.settings().first(), tReply.settings().second(), String_1410EC1E0(g_00000001415F6C40, 0));
        LeaveCriticalSection(&tLock);
    }
    if (tPending)
    {
        Function_1410EC1E0 tCall((Function_1410EC1E0&&)tPending);
        tPending.Clear();
        tCall(tReply.nStatus, tReply.settings());
    }
    Event_1410EC780* pEvent = &tOnReply;
    pEvent->Broadcast(tReply.nStatus, (Argument_1410EC780&)tReply.settings(), *(Argument_1410EC780*)tReply.pReason);
}
