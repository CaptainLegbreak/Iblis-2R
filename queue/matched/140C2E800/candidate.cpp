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
struct String_140C2E800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140C2E800() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_140C2E800()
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

struct Extra_140C2E800;
void sub_0000000140C2E170(Extra_140C2E800* pThis, const Extra_140C2E800* pOther);   // 0x0000000140C2E170

// Assigned through 0x140C2E170.
struct Extra_140C2E800
{
    void* p00;

    Extra_140C2E800& operator=(const Extra_140C2E800& tOther)
    {
        sub_0000000140C2E170(this, &tOther);
        return *this;
    }
};

// What an event carries, copied into the state when the lookup succeeds.
struct Info_140C2E800
{
    int nKind;                              // 0x00
    unsigned long long nTime;               // 0x08
    unsigned long long nA;                  // 0x10
    unsigned long long nB;                  // 0x18
    int nC;                                 // 0x20
    Extra_140C2E800 tExtra;                 // 0x28
};

struct Event_140C2E800
{
    char _unk0x00[8];
    Info_140C2E800 tInfo;                   // 0x08
};

struct State_140C2E800
{
    char _unk0x00[0x20];
    Info_140C2E800 tInfo;                   // 0x20
    char _unk0x50[0x2EA0 - 0x50];
    unsigned long long nEvents;             // 0x2EA0
    unsigned long long nLastTime;           // 0x2EA8
};

struct Handler_140C2E800
{
    char _unk0x00[8];
    State_140C2E800* pState;                // 0x08

    void sub_0000000140C2E800(Event_140C2E800* const& pEvent);
};

// Counts the event, and when the registry knows its owner, copies the event's details into the state.
// 0x0000000140C2E800
void Handler_140C2E800::sub_0000000140C2E800(Event_140C2E800* const& rEvent)
{
    Event_140C2E800* pEvent = rEvent;
    { String_140C2E800 sValue;
    pState->nLastTime = pEvent->tInfo.nTime;
    ++pState->nEvents;
    Manager* pManager = (Manager*)sub_0000000140C062C0();
    if (sub_0000000140C09180(pManager, (Owner*)pEvent, (String_140035890*)&sValue))
        pState->tInfo = pEvent->tInfo; }
}
