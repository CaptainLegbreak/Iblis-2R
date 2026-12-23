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
struct String_1404D5FF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_1404D5FF0()
    {
        pData = aBuffer;
        nSize = 0;
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_1404D5FF0()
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

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// A string assigned by copying the other's text (0x140069E00), skipping self-assignment.
struct Text_1404D5FF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    Text_1404D5FF0& operator=(const Text_1404D5FF0& tOther)
    {
        if (this != &tOther)
            ((String_140035890*)this)->assign(tOther.pData, tOther.nSize);
        return *this;
    }
};

struct Tail_1404D5FF0;
void sub_00000001404D5150(Tail_1404D5FF0* pThis, const Tail_1404D5FF0* pOther);   // 0x00000001404D5150

// Assigned through 0x1404D5150.
struct Tail_1404D5FF0
{
    void* p00;

    Tail_1404D5FF0& operator=(const Tail_1404D5FF0& tOther)
    {
        sub_00000001404D5150(this, &tOther);
        return *this;
    }
};

// The rest of an event's details: two strings, some values, then a part assigned on its own.
struct Extra_1404D5FF0
{
    Text_1404D5FF0 sFirst;                  // 0x00
    char _unk0x28[0x58 - 0x28];
    Text_1404D5FF0 sSecond;                 // 0x58
    char _unk0x80[0xF0 - 0x80];
    int nF0;                                // 0xF0
    unsigned long long nF8;                 // 0xF8
    unsigned long long n100;                // 0x100
    bool b108;                              // 0x108
    bool b109;                              // 0x109
    int n10C;                               // 0x10C
    Tail_1404D5FF0 tTail;                   // 0x110

    Extra_1404D5FF0& operator=(const Extra_1404D5FF0& tOther)
    {
        sFirst = tOther.sFirst;
        sSecond = tOther.sSecond;
        nF0 = tOther.nF0;
        nF8 = tOther.nF8;
        n100 = tOther.n100;
        b108 = tOther.b108;
        b109 = tOther.b109;
        n10C = tOther.n10C;
        tTail = tOther.tTail;
        return *this;
    }
};

// What an event carries, copied into the state when the lookup succeeds.
struct Info_1404D5FF0
{
    int nKind;                              // 0x00
    unsigned long long nTime;               // 0x08
    unsigned long long nA;                  // 0x10
    unsigned long long nB;                  // 0x18
    int nC;                                 // 0x20
    Extra_1404D5FF0 tExtra;                 // 0x28
};

struct Event_1404D5FF0
{
    char _unk0x00[8];
    Info_1404D5FF0 tInfo;                   // 0x08
};

struct State_1404D5FF0
{
    char _unk0x00[0x20];
    Info_1404D5FF0 tInfo;                   // 0x20
    char _unk0x160[0x530 - 0x160];
    unsigned long long nEvents;             // 0x530
    unsigned long long nLastTime;           // 0x538
};

struct Handler_1404D5FF0
{
    char _unk0x00[8];
    State_1404D5FF0* pState;                // 0x08

    void sub_00000001404D5FF0(Event_1404D5FF0* const& pEvent);
};

// Counts the event, and when the registry knows its owner, copies the event's details into the state.
// 0x00000001404D5FF0
void Handler_1404D5FF0::sub_00000001404D5FF0(Event_1404D5FF0* const& rEvent)
{
    Event_1404D5FF0* pEvent = rEvent;
    {
        String_1404D5FF0 sValue;
        pState->nLastTime = pEvent->tInfo.nTime;
        ++pState->nEvents;
        Manager* pManager = (Manager*)sub_0000000140C062C0();
        if (sub_0000000140C09180(pManager, (Owner*)pEvent, (String_140035890*)&sValue))
            pState->tInfo = pEvent->tInfo;
    }
}
