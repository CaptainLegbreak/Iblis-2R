// Handles a reply: when it went well hands its two settings to the service under the lock, then runs the pending
// completion callback once (moved out first, so the slot is empty while it runs) and tells the listeners.
struct CRITICAL_SECTION_141067F10 { char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_141067F10* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_141067F10* lpCriticalSection);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// The settings sub-message and the reply (protobuf; a missing sub-message reads as the default instance's).
struct Settings_141067F10
{
    char unk0x00[0x18];
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20

    void* first() const;
    void* second() const;

    static Settings_141067F10* default_instance_;   // 0x0000000141D20718
    // iblis: differs this unit reads the default instance's two fields, so it needs the message type
};
inline void* Settings_141067F10::first() const { return pFirst ? pFirst : default_instance_->pFirst; }
inline void* Settings_141067F10::second() const { return pSecond ? pSecond : default_instance_->pSecond; }

struct Reply_141067F10
{
    char unk0x00[0x18];
    Settings_141067F10* pSettings;          // 0x18
    char unk0x20[0x10];
    void* pReason;                          // 0x30
    int nStatus;                            // 0x38

    const Settings_141067F10& settings() const;

    static Reply_141067F10* default_instance_;   // 0x0000000141D20920
    // iblis: differs this unit reads the default instance's sub-message, so it needs the message type
};
inline const Settings_141067F10& Reply_141067F10::settings() const { const Settings_141067F10* p = pSettings; return p != nullptr ? *p : *default_instance_->pSettings; }

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct String_141067F10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_141067F10(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    ~String_141067F10()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Service_1410B0180
{
    void Set(void* pFirst, void* pSecond, const String_141067F10& tReason);   // 0x00000001410B0180
};

struct Argument_1410684A0;
struct Event_1410684A0
{
    void Broadcast(int nA, Argument_1410684A0& tB, Argument_1410684A0& tC);   // 0x00000001410684A0
};

struct Status_141067F10
{
    int nValue;

    Status_141067F10(int n) : nValue(n) {}
};

struct Callable_141067F10
{
    virtual void Destroy(int nFlags);
    virtual void Call(Status_141067F10& tStatus, const Settings_141067F10& tSettings);
};

struct Function_141067F10
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    Function_141067F10() { tTagged.nValue = 1; }
    Function_141067F10(Function_141067F10&& o)
    {
        tTagged.nValue = 1;
        sub_000000014007FF80(&tTagged.nValue, &o.tTagged.nValue);
    }
    ~Function_141067F10() { Clear(); }

    Callable_141067F10* Get() { return (*(const unsigned char*)&tTagged.nValue & 1) ? (Callable_141067F10*)(tTagged.nValue & ~1ull) : (Callable_141067F10*)this; }
    explicit operator bool() { return Get() != nullptr; }
    void Clear()
    {
        Callable_141067F10* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
    void operator()(Status_141067F10 tStatus, const Settings_141067F10& tSettings) { Get()->Call(tStatus, tSettings); }
};

struct Session_141067F10
{
    char unk0x00[0x28];
    Service_1410B0180* pService;                         // 0x28
    CRITICAL_SECTION_141067F10 tLock;       // 0x30
    Event_1410684A0 tOnReply;               // 0x58
    char unk0x59[0x9F];
    Function_141067F10 tPending;            // 0xF8

    void OnReply(const Reply_141067F10& tReply);
};

// 0x0000000141067F10
void Session_141067F10::OnReply(const Reply_141067F10& tReply)
{
    if (tReply.nStatus == 0)
    {
        EnterCriticalSection(&tLock);
        Service_1410B0180* pTarget = pService;
        pTarget->Set(tReply.settings().first(), tReply.settings().second(), String_141067F10(g_0000000141568C30, 0));
        LeaveCriticalSection(&tLock);
    }
    Event_1410684A0* pEvent = &tOnReply;
    pEvent->Broadcast(tReply.nStatus, (Argument_1410684A0&)tReply.settings(), *(Argument_1410684A0*)tReply.pReason);
    if (tPending)
    {
        Function_141067F10 tCall((Function_141067F10&&)tPending);
        tPending.Clear();
        tCall(tReply.nStatus, tReply.settings());
    }
}
