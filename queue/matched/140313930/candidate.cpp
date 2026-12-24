struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930
{
    int nId;
};

struct PlayerData_140313930
{
    char unk0x00[0xF0];
    Target_140313930* pTarget;                     // 0xF0
};

struct Unit_140313930
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_140313930* pPlayerData;             // 0x10
};

void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

// Sends a fixed-length name (0xB characters) for a player unit's target to the event sink.
// 0x0000000140313930
void sub_0000000140313930(void* pUnused, Unit_140313930* pUnit, const char* szName)
{
    if (!pUnit || pUnit->nUnitType != 0)
        return;
    Target_140313930* pTarget = pUnit->pPlayerData->pTarget;
    if (!pTarget)
        return;
    sub_00000001403147B0(pTarget);
    int nId = pTarget->nId;
    StringRange_140313930 name = { szName, szName + 0xB };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(nId, &name);
}
