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
struct String_140BB38B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140BB38B0() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_140BB38B0()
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

struct Extra_140BB38B0;
void sub_0000000140BB3280(Extra_140BB38B0* pThis, const Extra_140BB38B0* pOther);   // 0x0000000140BB3280

// Assigned through 0x140BB3280.
struct Extra_140BB38B0
{
    void* p00;

    Extra_140BB38B0& operator=(const Extra_140BB38B0& tOther)
    {
        sub_0000000140BB3280(this, &tOther);
        return *this;
    }
};

// What an event carries, copied into the state when the lookup succeeds.
struct Info_140BB38B0
{
    int nKind;                              // 0x00
    unsigned long long nTime;               // 0x08
    unsigned long long nA;                  // 0x10
    unsigned long long nB;                  // 0x18
    int nC;                                 // 0x20
    Extra_140BB38B0 tExtra;                 // 0x28
};

struct Event_140BB38B0
{
    char _unk0x00[8];
    Info_140BB38B0 tInfo;                   // 0x08
};

struct State_140BB38B0
{
    char _unk0x00[0x20];
    Info_140BB38B0 tInfo;                   // 0x20
    char _unk0x50[0x2EA0 - 0x50];
    unsigned long long nEvents;             // 0x2EA0
    unsigned long long nLastTime;           // 0x2EA8
};

struct Handler_140BB38B0
{
    char _unk0x00[8];
    State_140BB38B0* pState;                // 0x08

    void sub_0000000140BB38B0(Event_140BB38B0* const& pEvent);
};

// Counts the event, and when the registry knows its owner, copies the event's details into the state.
// 0x0000000140BB38B0
void Handler_140BB38B0::sub_0000000140BB38B0(Event_140BB38B0* const& rEvent)
{
    Event_140BB38B0* pEvent = rEvent;
    { String_140BB38B0 sValue;
    pState->nLastTime = pEvent->tInfo.nTime;
    ++pState->nEvents;
    Manager* pManager = (Manager*)sub_0000000140B8B7B0();
    if (sub_0000000140B8E4B0(pManager, (Owner*)pEvent, (String_1400357E0*)&sValue))
        pState->tInfo = pEvent->tInfo; }
}
