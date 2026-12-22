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
struct String_140C27D10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140C27D10() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_140C27D10()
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

struct Event_140C27D10
{
    char _unk0x00[8];
    int nType;                              // 0x08
    char _unk0x0C[0x28 - 0x0C];
    int nReason;                            // 0x28
};

struct State_140C27D10
{
    char _unk0x00[0xEF24];
    unsigned short nA;                      // 0xEF24
    unsigned short nB;                      // 0xEF26
    int nStatus;                            // 0xEF28
    char _unk0xEF2C[0xEF38 - 0xEF2C];
    unsigned short nDefaultB;               // 0xEF38
};

struct Handler_140C27D10
{
    char _unk0x00[8];
    State_140C27D10* pState;                // 0x08

    void sub_0000000140C27D10(Event_140C27D10* const& pEvent);
};

// Sets the state's status from the event: 2 when a type-1 event's owner is known (and not for reason 12),
// 3 for types 3 and 4, otherwise 4.
// 0x0000000140C27D10
void Handler_140C27D10::sub_0000000140C27D10(Event_140C27D10* const& rEvent)
{
    Event_140C27D10* pEvent = rEvent;
    String_140C27D10 sValue;
    Manager* pManager = (Manager*)sub_0000000140C062C0();
    bool bFound = sub_0000000140C09180(pManager, (Owner*)pEvent, (String_140035890*)&sValue);
    if (pEvent->nType == 1)
    {
        if (pEvent->nReason != 12 && bFound)
        {
            pState->nStatus = 2;
            pState->nA = 0;
            pState->nB = pState->nDefaultB;
        }
        else
            pState->nStatus = 4;
    }
    else if (pEvent->nType == 3 || pEvent->nType == 4)
        pState->nStatus = 3;
    else
        pState->nStatus = 4;
}
