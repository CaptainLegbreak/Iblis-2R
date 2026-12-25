unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_14012B230(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_14012B230
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_14012B230
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData;
    bool bEnabled;

    Event_14012B230(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
        bEnabled = true;
        pData = nullptr;
    }

    ~Event_14012B230()
    {
        if (pData)
            reinterpret_cast<Heap_14012B230*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_14012B230
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14012B230* pEvent);
    char pad008[0xB1];
    bool bB9;                               // 0x0B9
    char pad0BA[0x16];
    void* p0D0;                             // 0x0D0
    char pad0D8;
    bool bD9;                               // 0x0D9
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Unit;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Unit_14012B230
{
    int nType;                              // 0x000
    char unk0x004[0x04];
    unsigned int nId;                       // 0x008
    int nMode;                              // 0x00C
    char unk0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
    unsigned int nFlags2;                   // 0x128
};

bool sub_000000014008FC90(int nPanel, int nMode, bool bNotify);   // 0x000000014008FC90
void sub_000000014008F820(int nPanel);   // 0x000000014008F820
void sub_000000014008FB30(int nPanel);   // 0x000000014008FB30
const char* sub_000000014008FF60(int);   // 0x000000014008FF60
void sub_00000001405ED370(void*, bool);   // 0x00000001405ED370
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_0000000140090600(bool bOpen, bool bNotify);   // 0x0000000140090600
void sub_0000000140090420(bool bOpen, bool bNotify);   // 0x0000000140090420
void sub_00000001400800A0(int nValue);   // 0x00000001400800A0
struct Settings_077F30
{
    char pad000[0x5C];
    unsigned char n5C;                      // 0x05C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern bool g_0000000141DDF000[32];   // 0x0000000141DDF000

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// The event that says that a panel opened or closed, made whole in each arm.
inline Event_14012B230 MakePanelEvent(bool bOpen)
{
    if (bOpen)
        return Event_14012B230(HashName_14012B230("PanelManager"), HashName_14012B230("OpenPanel"));
    return Event_14012B230(HashName_14012B230("PanelManager"), HashName_14012B230("ClosePanel"));
}

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_14012B230(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = g_0000000141DDF000[nPanel];
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D |\
| nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_14012B230* pPlayer = reinterpret_cast<Unit_14012B230*>(sub_000000014006B290(g_PlayerIndex));
    const bool bAlive = pPlayer && pPlayer->nType == 0 && !(pPlayer->nFlags & 0x10000) && pPlayer->nMode != 0 && pPlayer->nMode != 0x11;
    switch (nMode)
    {
    case PANEL_OPEN:
        if (bAlive | !pPlayer)
            g_0000000141DDF000[nPanel] = true;
        break;
    case PANEL_CLOSE:
        g_0000000141DDF000[nPanel] = false;
        break;
    case PANEL_TOGGLE:
        if (bAlive | !pPlayer |\
| nPanel == 5)
            g_0000000141DDF000[nPanel] = !bWasOpen;
        break;
    }
    const bool bOpen = g_0000000141DDF000[nPanel];
    if (!bWasOpen && bOpen)
        sub_000000014008F820(nPanel);
    else if (bWasOpen && !bOpen)
        sub_000000014008FB30(nPanel);
    if (bWasOpen != bOpen && !g_0000000141DCF25F)
    {
        switch (nPanel)
        {
        case 11:
        case 13:
        case 22:
        case 24:
        case 25:
            sub_00000001400800A0(bOpen ? 3 : 0);
            break;
        case 1:
        case 4:
            sub_0000000140090420(bOpen, bNotify);
            break;
        case 2:
        case 14:
        case 15:
        case 19:
        case 21:
        case 30:
            sub_0000000140090600(bOpen, bNotify);
            break;
        }
    }
    const char* szName = sub_000000014008FF60(nPanel);
    if (szName)
    {
        Event_14012B230 tEvent = MakePanelEvent(bOpen);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_14012B230*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_14012B230* pManager = reinterpret_cast<Manager_14012B230*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct JsonMember;
// A RapidJSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union { int nInt; unsigned int nUint; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    bool IsBool() const { return (nFlags >> 3) & 1; }
    bool IsTrue() const { return nFlags == 10; }
    bool IsNumber() const { return (nFlags >> 4) & 1; }
    bool IsInt() const { return (nFlags >> 5) & 1; }
    bool IsUint() const { return (nFlags >> 6) & 1; }
    bool IsString() const { return (nFlags >> 10) & 1; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct MemberIterator_140066420
{
    JsonMember* pMember;

    MemberIterator_140066420() {}
    MemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    explicit MemberIterator_140066420(JsonMember* p) : pMember(p) {}
    bool operator!=(MemberIterator_140066420 tOther) const { return pMember != tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
// The iterator over a constant object, made from the other one.
struct ConstMemberIterator
{
    const JsonMember* pMember;

    ConstMemberIterator() {}
    explicit ConstMemberIterator(const JsonMember* p) : pMember(p) {}
    ConstMemberIterator(const ConstMemberIterator& o) : pMember(o.pMember) {}
    ConstMemberIterator(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    bool operator!=(ConstMemberIterator tOther) const { return pMember != tOther.pMember; }
    const JsonMember* operator->() const { return pMember; }
};
struct Object_140066420
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140066420 MemberEnd() { return MemberIterator_140066420(GetMembers() + nCount); }
    ConstMemberIterator MemberEnd() const { return ConstMemberIterator(GetMembers() + nCount); }
    MemberIterator_140066420 FindMember(const char* pName);   // 0x0000000140066420
    ConstMemberIterator FindMember(const char* pName) const { return const_cast<Object_140066420&>(*this).FindMember(pName); }
};

struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x38];
};
// The settings: a JSON document, built on first use.
struct Object_0000000140755B80
{
    Object_0000000140755B80();   // 0x0000000140063E90
    ~Object_0000000140755B80() { Clear(); }
    void Clear();   // 0x0000000140064970

    char aHead[0x20];                       // 0x00
    Member_0000000140064AF0 tMember;        // 0x20
};
__forceinline Object_140066420* TheSettings()
{
    static Object_0000000140755B80 s_tObject;
    return reinterpret_cast<Object_140066420*>(&s_tObject);
}
extern bool g_0000000141E07BCF;   // 0x0000000141E07BCF
struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141D3AED0;   // 0x0000000141D3AED0

struct SettingsLock
{
    SettingsLock() { AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141D3AED0)); }
    ~SettingsLock() { ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141D3AED0)); }
};

// Gives the setting called szName; false when the settings are not loaded, have no such name, or hold another type.
__forceinline bool TryGet(const char* szName, unsigned int& nValue)
{
    if (!g_0000000141E07BCF)
        return false;
    SettingsLock tLock;
    Object_140066420* pSettings = TheSettings();
    MemberIterator_140066420 tMember = pSettings->FindMember(szName);
    if (tMember != pSettings->MemberEnd())
    {
        nValue = tMember->value.nUint;
        return true;
    }
    return false;
}

extern unsigned char g_0000000141C79061;   // 0x0000000141C79061
bool sub_000000014075BF80(const char* szName, unsigned int nValue);   // 0x000000014075BF80

// Opens or closes the help panel for a living player, and notes in the settings that it was seen.
// 0x000000014012B230
void sub_000000014012B230()
{
    if (g_0000000141C79061)
        return;
    Unit_14012B230* pPlayer = reinterpret_cast<Unit_14012B230*>(sub_000000014006B290(g_PlayerIndex));
    if (!pPlayer |\
| pPlayer->nMode == 0x11)
        return;
    SetPanel_14012B230(0x1B, PANEL_TOGGLE, true);
    unsigned int nSeen = 0;
    TryGet("Help Menu", nSeen);
    if (!nSeen)
        sub_000000014075BF80("Help Menu", 1);
}
