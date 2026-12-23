struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_140D4BA40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140D4BA40() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_140D4BA40()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Manager;
struct Owner;
bool sub_0000000140C09180(Manager* pManager, Owner* pKey, String_140035890* pValue);   // 0x0000000140C09180

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// The default allocator object.
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// Options for the message shown: an optional buffer freed on the default allocator, and a flag.
struct MessageOptions_140D4BA40
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140D4BA40() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140D4BA40()
    {
        if (pBuffer)
            reinterpret_cast<IAllocator_00000001415B6610*>((char*)&g_0000000141A87F18)->Free(pBuffer);
    }
};
void sub_0000000140656520(const char* pText, void* pButton, MessageOptions_140D4BA40* pOptions);   // 0x0000000140656520

void sub_0000000140D4B640();   // 0x0000000140D4B640

struct Control;
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0

struct Panel_140D4BA40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void SetEnabled(bool bEnabled);   // slot 23 (+0xB8)
};

struct ControlState_140D4BA40
{
    char _unk0x00[0x57A];
    bool b57A;                              // 0x57A
};

struct Screen_140D4BA40
{
    char _unk0x00[0x1A0];
    Panel_140D4BA40* pPanel;                // 0x1A0
    ControlState_140D4BA40* pControl;       // 0x1A8
};

struct Event_140D4BA40;

struct Handler_140D4BA40
{
    char _unk0x00[0x10];
    Screen_140D4BA40* pScreen;              // 0x10

    void sub_0000000140D4BA40(Event_140D4BA40* const& pEvent);
};

// When the registry knows the event's owner, carries on (0x140D4B640); otherwise shows the looked-up text with an
// OK button, re-enables the panel and refreshes the control.
// 0x0000000140D4BA40
void Handler_140D4BA40::sub_0000000140D4BA40(Event_140D4BA40* const& rEvent)
{
    Event_140D4BA40* pEvent = rEvent;
    String_140D4BA40 sValue;
    Manager* pManager = (Manager*)sub_0000000140C062C0();
    if (sub_0000000140C09180(pManager, (Owner*)pEvent, (String_140035890*)&sValue))
    {
        sub_0000000140D4B640();
        return;
    }
    {
        MessageOptions_140D4BA40 tOptions;
        StringView_1401EB9D0 tName = { "strOk", 5 };
        sub_0000000140656520(sValue.pData, sub_00000001404C3C50(&tName), &tOptions);
    }
    pScreen->pPanel->SetEnabled(true);
    ControlState_140D4BA40* pControl = pScreen->pControl;
    pControl->b57A = false;
    sub_000000014066E0F0((Control*)pControl);
}
