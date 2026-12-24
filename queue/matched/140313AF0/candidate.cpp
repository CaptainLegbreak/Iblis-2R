struct StringRange_140313AF0
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140313AF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313AF0* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930
{
    int nId;
};

struct PlayerData_140313AF0
{
    char unk0x00[0xF0];
    Target_140313930* pTarget;                     // 0xF0
};

struct Unit_140313AF0
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_140313AF0* pPlayerData;             // 0x10
};

void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

// Sends a fixed-length name (0xA characters) for a player unit's target to the event sink.
struct D2GameStrc;
struct D2UnitStrc;

// 0x0000000140313AF0
void sub_0000000140313AF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    void* pUnused = (void*)pGame;
    Unit_140313AF0* pUnit = (Unit_140313AF0*)pPlayer;
    const char* szName = (const char*)pArg;
    if (!pUnit || pUnit->nUnitType != 0)
        return;
    Target_140313930* pTarget = pUnit->pPlayerData->pTarget;
    if (!pTarget)
        return;
    sub_00000001403147B0(pTarget);
    int nId = pTarget->nId;
    StringRange_140313AF0 name = { szName, szName + 0xA };
    reinterpret_cast<IEventSink_140313AF0*>(g_0000000141915830)->Send(nId, &name);
}
