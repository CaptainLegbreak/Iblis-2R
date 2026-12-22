struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;                  // 0x5C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_00000001419F525C;   // 0x00000001419F525C
bool sub_000000014008C7B0();   // 0x000000014008C7B0
bool sub_00000001402CB910(unsigned char nMode, int nKind);   // 0x00000001402CB910

static inline unsigned char GetExpansion_1400A0720()
{
    if (g_0000000141E11688)
        return g_0000000141E11688->n5C;
    return sub_000000014008C7B0() ? 3 : 2;
}

static inline bool IsClassic_1400A0720()
{
    Settings_077F30* pSettings = g_0000000141E11688;
    return pSettings ? pSettings->n5C == 1 : false;
}

// The layout file a UI panel is built from; some depend on the game's version or on the resolution.
// 0x00000001400A0720
const char* sub_00000001400A0720(long long nPanel)
{
    unsigned char nVersion;
    if (g_0000000141E11688)
        nVersion = g_0000000141E11688->n5C;
    else
        nVersion = sub_000000014008C7B0() ? 3 : 2;
    Settings_077F30* pSettings = g_0000000141E11688;
    (void)pSettings;
    switch (nPanel)
    {
    case 10: return "AutoMap";
    case 2: return "CharacterStatsPanel";
    case 5: return "ChatPanel";
    case 27: return "HelpPanel";
    case 28: return "HelpButtonPanel";
    case 30: return "HirelingInventoryPanel";
    case 25: return "HoradricCubeLayout";
    case 0: return "HUDPanel";
    case 13: return "ImbueItemsPanel";
    case 1: return !IsClassic_1400A0720() ? "PlayerInventoryExpansionLayout" : "PlayerInventoryOriginalLayout";
    case 12: return "ShowItemsPanel";
    case 31: return "LootFilterOptionsPanel";
    case 23: return g_00000001419F525C == 1 ? "MessageLogPanel_800x600" : "MessageLogPanel_640x480";
    case 20: return "MiniMenuPanel";
    case 21: return "PartyPanel";
    case 9: return sub_00000001402CB910(nVersion, 12) ? "PauseLayoutGarden" : "PauseLayout";
    case 14: return !IsClassic_1400A0720() ? "QuestLogPanelExpansion" : "QuestLogPanelOriginal";
    case 15: return "ScrollOfInifuss";
    case 4: return "SkillsTreePanel";
    case 3: return "SkillSelect";
    case 24: return !IsClassic_1400A0720() ? "BankExpansionLayout" : "BankOriginalLayout";
    case 22: return "TradeLayout";
    case 11: return "VendorPanelLayout";
    case 19: return !IsClassic_1400A0720() ? "WaypointsPanelExpansion" : "WaypointsPanelOriginal";
    }
    return nullptr;
}
