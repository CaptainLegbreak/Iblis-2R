struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;
};

struct PlayerData_14035EB80
{
    char unk0x00[0xF0];
    Target_14035EB80* pTarget;                     // 0xF0
};

struct Unit_14035EB80
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_14035EB80* pPlayerData;             // 0x10
};

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

// Sends a fixed-length name (0xB characters) for a player unit's target to the event sink.
// 0x000000014035EB80
void sub_000000014035EB80(void* pUnused, Unit_14035EB80* pUnit, const char* szName)
{
    if (!pUnit || pUnit->nUnitType != 0)
        return;
    Target_14035EB80* pTarget = pUnit->pPlayerData->pTarget;
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    int nId = pTarget->nId;
    StringRange_14035EB80 name = { szName, szName + 0xB };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(nId, &name);
}
