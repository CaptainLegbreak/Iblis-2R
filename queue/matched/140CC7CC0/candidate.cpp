struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_140CC7CC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140CC7CC0() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_140CC7CC0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Manager;
struct Owner;
bool sub_0000000140B8E4B0(Manager* pManager, Owner* pKey, String_1400357E0* pValue);   // 0x0000000140B8E4B0

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// The default allocator object.
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// Options for the message shown: an optional buffer freed on the default allocator, and a flag.
struct MessageOptions_140CC7CC0
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140CC7CC0() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140CC7CC0()
    {
        if (pBuffer)
            reinterpret_cast<IAllocator_0000000141527E90*>((char*)&g_0000000141998D18)->Free(pBuffer);
    }
};
void sub_00000001405E6BF0(const char* pText, void* pButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0

void sub_0000000140CC78C0();   // 0x0000000140CC78C0

struct Control;
void sub_00000001405FE7B0(Control* pControl);   // 0x00000001405FE7B0

struct Panel_140CC7CC0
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

struct ControlState_140CC7CC0
{
    char _unk0x00[0x57A];
    bool b57A;                              // 0x57A
};

struct Screen_140CC7CC0
{
    char _unk0x00[0x1A0];
    Panel_140CC7CC0* pPanel;                // 0x1A0
    ControlState_140CC7CC0* pControl;       // 0x1A8
};

struct Event_140CC7CC0;

struct Handler_140CC7CC0
{
    char _unk0x00[0x10];
    Screen_140CC7CC0* pScreen;              // 0x10

    void sub_0000000140CC7CC0(Event_140CC7CC0* const& pEvent);
};

// When the registry knows the event's owner, carries on (0x140CC78C0); otherwise shows the looked-up text with an
// OK button, re-enables the panel and refreshes the control.
// 0x0000000140CC7CC0
void Handler_140CC7CC0::sub_0000000140CC7CC0(Event_140CC7CC0* const& rEvent)
{
    Event_140CC7CC0* pEvent = rEvent;
    String_140CC7CC0 sValue;
    Manager* pManager = (Manager*)sub_0000000140B8B7B0();
    if (sub_0000000140B8E4B0(pManager, (Owner*)pEvent, (String_1400357E0*)&sValue))
    {
        sub_0000000140CC78C0();
        return;
    }
    {
        MessageOptions_140CC7CC0 tOptions;
        StringView_1401A9400 tName = { "strOk", 5 };
        sub_00000001405E6BF0(sValue.pData, sub_0000000140477D70(&tName), &tOptions);
    }
    pScreen->pPanel->SetEnabled(true);
    ControlState_140CC7CC0* pControl = pScreen->pControl;
    pControl->b57A = false;
    sub_00000001405FE7B0((Control*)pControl);
}
