struct StringRange_14035ED40
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035ED40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035ED40* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;
};

struct PlayerData_14035ED40
{
    char unk0x00[0xF0];
    Target_14035EB80* pTarget;                     // 0xF0
};

struct Unit_14035ED40
{
    int nUnitType;                          // 0x00
    char unk0x04[0x10 - 4];
    PlayerData_14035ED40* pPlayerData;             // 0x10
};

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

// Sends a fixed-length name (0xA characters) for a player unit's target to the event sink.
struct D2GameStrc;
struct D2UnitStrc;

// 0x000000014035ED40
void sub_000000014035ED40(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    void* pUnused = (void*)pGame;
    Unit_14035ED40* pUnit = (Unit_14035ED40*)pPlayer;
    const char* szName = (const char*)pArg;
    if (!pUnit || pUnit->nUnitType != 0)
        return;
    Target_14035EB80* pTarget = pUnit->pPlayerData->pTarget;
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    int nId = pTarget->nId;
    StringRange_14035ED40 name = { szName, szName + 0xA };
    reinterpret_cast<IEventSink_14035ED40*>(g_0000000141A04A30)->Send(nId, &name);
}
