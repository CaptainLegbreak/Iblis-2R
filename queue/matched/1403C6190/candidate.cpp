struct StringRange_1403C6190
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_1403C6190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_1403C6190* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;
};

struct PlayerData_1403C6190
{
    char unk0x00[0xF0];
    Target_14035EB80* pTarget;              // 0xF0
};

struct Unit_1403C6190
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_1403C6190* pPlayerData;      // 0x10
};

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

struct Message_1403C6190
{
    unsigned char nCommand;                 // 0x00
    unsigned char nArg;                     // 0x01
};

// Sends the two-byte message 0x77 0x14 for a player unit's target to the event sink.
// 0x00000001403C6190
bool sub_00000001403C6190(void* pUnused, Unit_1403C6190* pUnit)
{
    if (!pUnit || pUnit->nUnitType != 0)
        return true;

    Message_1403C6190 tMessage;
    tMessage.nCommand = 0x77;
    tMessage.nArg = 0x14;
    Target_14035EB80* pTarget = pUnit->pPlayerData->pTarget;
    if (pTarget)
    {
        sub_000000014035FA10(pTarget);
        int nId = pTarget->nId;
        StringRange_1403C6190 message = { (const char*)&tMessage, (const char*)&tMessage + sizeof(tMessage) };
        reinterpret_cast<IEventSink_1403C6190*>(g_0000000141A04A30)->Send(nId, &message);
    }
    return true;
}
