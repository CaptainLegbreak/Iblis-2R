// 0x0000000141484670  D2Client\src\UI\Widgets\ChronicleRewardsPanelEntry.cpp
// D2R-only (Chronicle). Applies a rewards-panel entry's toggle: the entry's reward (+0x558) picks a state (0xDB,
// 0xDA, 0xDC) of the local player; when the state differs from the wanted one (+0xB88 of the panel at +0x588),
// it is sent through 0x1400EC780 (message 0x65). An unknown reward is logged.

struct D2UnitStrc;

struct ChronicleRewardsPanel
{
    unsigned char pad0000[0xB88];
    bool bEnabled;                                     // +0xB88
};

struct ChronicleRewardsPanelEntry
{
    unsigned char pad0000[0x558];
    unsigned char nReward;                             // +0x558
    unsigned char pad0559[0x588 - 0x559];
    ChronicleRewardsPanel* pPanel;                     // +0x588
};

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void sub_00000001400EC780_SendStateToggle(char nMessage, int nState, int bEnabled, int bExtra);   // 0x00000001400EC780
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

inline bool CHRONICLE_HasState(int nState)
{
    return STATES_CheckState(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), nState) != 0;
}

// 0x0000000141484670
void sub_0000000141484670_ApplyReward(ChronicleRewardsPanelEntry* pEntry)
{
    const bool bEnabled = pEntry->pPanel->bEnabled;
    switch (pEntry->nReward)
    {
    case 0:
        if (bEnabled != CHRONICLE_HasState(0xDB))
        {
            sub_00000001400EC780_SendStateToggle(0x65, 0xDB, bEnabled, 0);
        }
        break;
    case 1:
        if (bEnabled != CHRONICLE_HasState(0xDA))
        {
            sub_00000001400EC780_SendStateToggle(0x65, 0xDA, bEnabled, 0);
        }
        break;
    case 2:
        if (bEnabled != CHRONICLE_HasState(0xDC))
        {
            sub_00000001400EC780_SendStateToggle(0x65, 0xDC, bEnabled, bEnabled != 0);
        }
        break;
    default:
#line 116 "D2Client\\src\\UI\\Widgets\\ChronicleRewardsPanelEntry.cpp"
        sub_000000014123B050_Log("\"Chronicle\"", 3, __FILE__, __LINE__, "Attempted to activate a reward of value %d", pEntry->nReward);
        break;
    }
}
