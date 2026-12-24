extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct StringRange_140320700
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140320700
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140320700* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930
{
    int nId;
};

struct PlayerData_140320700
{
    char unk0x00[0xF0];
    Target_140313930* pTarget;              // 0xF0
};

struct Unit_140320700
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_140320700* pPlayerData;      // 0x10
};

void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

struct Header_140320700
{
    unsigned char nCommand;                 // 0x00
    unsigned char nArg;                     // 0x01
    unsigned char nKind;                    // 0x02
    unsigned char n03;                      // 0x03
};
struct Message_140320700
{
    Header_140320700 tHeader;               // 0x00
    short n04;                              // 0x04
};

// Sends the message 0x5D (kind 2) with one argument for a player unit's target to the event sink.
// 0x0000000140320700
void sub_0000000140320700(Unit_140320700* pUnit, unsigned char nArg)
{
    Message_140320700 tMessage;
    Header_140320700& tHeader = tMessage.tHeader;
    reinterpret_cast<int&>(tHeader) = 0;
    tHeader.nCommand = 0x5D;
    tHeader.nKind = 2;
    tHeader.nArg = nArg;
    if (!pUnit || pUnit->nUnitType != 0)
        return;
    PlayerData_140320700* pPlayerData = pUnit->pPlayerData;
    _ReadWriteBarrier();   // non-original: keeps the stores around it apart
    tMessage.n04 = 0;
    Target_140313930* pTarget = pPlayerData->pTarget;
    // non-original: the header is copied onto itself; the original built it in a slot shared with the message
    volatile int& rHeader = reinterpret_cast<volatile int&>(tHeader);
    rHeader = rHeader;
    if (pTarget)
    {
        sub_00000001403147B0(pTarget);
        int nId = pTarget->nId;
        StringRange_140320700 message = { (const char*)&tMessage, (const char*)&tMessage + sizeof(tMessage) };
        reinterpret_cast<IEventSink_140320700*>(g_0000000141915830)->Send(nId, &message);
    }
}
