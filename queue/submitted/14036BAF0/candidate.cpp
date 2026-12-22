extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct StringRange_14036BAF0
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14036BAF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14036BAF0* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;
};

struct PlayerData_14036BAF0
{
    char unk0x00[0xF0];
    Target_14035EB80* pTarget;              // 0xF0
};

struct Unit_14036BAF0
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_14036BAF0* pPlayerData;      // 0x10
};

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

struct Header_14036BAF0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nArg;                     // 0x01
    unsigned char nKind;                    // 0x02
    unsigned char n03;                      // 0x03
};
struct Message_14036BAF0
{
    Header_14036BAF0 tHeader;               // 0x00
    short n04;                              // 0x04
};

// Sends the message 0x5D (kind 2) with one argument for a player unit's target to the event sink.
// 0x000000014036BAF0
void sub_000000014036BAF0(Unit_14036BAF0* pUnit, unsigned char nArg)
{
    Message_14036BAF0 tMessage;
    Header_14036BAF0& tHeader = tMessage.tHeader;
    reinterpret_cast<int&>(tHeader) = 0;
    tHeader.nCommand = 0x5D;
    tHeader.nKind = 2;
    tHeader.nArg = nArg;
    if (!pUnit || pUnit->nUnitType != 0)
        return;
    PlayerData_14036BAF0* pPlayerData = pUnit->pPlayerData;
    _ReadWriteBarrier();   // non-original: keeps the stores around it apart
    tMessage.n04 = 0;
    Target_14035EB80* pTarget = pPlayerData->pTarget;
    // non-original: the header is copied onto itself; the original built it in a slot shared with the message
    volatile int& rHeader = reinterpret_cast<volatile int&>(tHeader);
    rHeader = rHeader;
    if (pTarget)
    {
        sub_000000014035FA10(pTarget);
        int nId = pTarget->nId;
        StringRange_14036BAF0 message = { (const char*)&tMessage, (const char*)&tMessage + sizeof(tMessage) };
        reinterpret_cast<IEventSink_14036BAF0*>(g_0000000141A04A30)->Send(nId, &message);
    }
}
