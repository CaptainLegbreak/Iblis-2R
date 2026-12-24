struct StringRange_14037A4F0
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14037A4F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14037A4F0* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930
{
    int nId;
};

struct PlayerData_14037A4F0
{
    char unk0x00[0xF0];
    Target_140313930* pTarget;              // 0xF0
};

struct Unit_14037A4F0
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_14037A4F0* pPlayerData;      // 0x10
};

void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

struct Message_14037A4F0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nArg;                     // 0x01
};

// Sends the two-byte message 0x77 0x14 for a player unit's target to the event sink.
// 0x000000014037A4F0
bool sub_000000014037A4F0(void* pUnused, Unit_14037A4F0* pUnit)
{
    if (!pUnit || pUnit->nUnitType != 0)
        return true;

    Message_14037A4F0 tMessage;
    tMessage.nCommand = 0x77;
    tMessage.nArg = 0x14;
    Target_140313930* pTarget = pUnit->pPlayerData->pTarget;
    if (pTarget)
    {
        sub_00000001403147B0(pTarget);
        int nId = pTarget->nId;
        StringRange_14037A4F0 message = { (const char*)&tMessage, (const char*)&tMessage + sizeof(tMessage) };
        reinterpret_cast<IEventSink_14037A4F0*>(g_0000000141915830)->Send(nId, &message);
    }
    return true;
}
