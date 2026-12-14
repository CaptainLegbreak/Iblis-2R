// 0x0000000140CB2170  panel event handler: one event pair runs the panel's own handler, another
// forwards a settings block to the UI when its flag is set; every event then goes to the base handler.

struct Event_140CB2170
{
    unsigned long long nCategory;   // 0x00
    unsigned long long nName;       // 0x08
};

struct Block_140CB2170
{
    int nValue;                     // 0x00
    bool bEnabled;                  // 0x04
};

struct Settings_140CB2170
{
    char pad0x00[0x12E4];
    Block_140CB2170 tBlock;         // 0x12E4
};

struct Panel_140CB2170
{
    char pad0x00[0x210];
    Settings_140CB2170* pSettings;  // 0x210
};

extern const char g_00000001417422B9[];   // 0x00000001417422B9
extern const char g_00000001417430C9[];   // 0x00000001417430C9
extern const char g_00000001417177B1[];   // 0x00000001417177B1
extern const char g_0000000141720D29[];   // 0x0000000141720D29
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

unsigned long long sub_00000001400649B0(const char* szName, unsigned long long nSeed);   // 0x00000001400649B0
void sub_000000014010D180(void* pTarget, unsigned long long nHash, void* pData);   // 0x000000014010D180
void sub_0000000140692AC0(Panel_140CB2170* pPanel, Event_140CB2170* pEvent);   // 0x0000000140692AC0
void sub_0000000140CB2240(Panel_140CB2170* pPanel);   // 0x0000000140CB2240

// 0x0000000140CB2170
void sub_0000000140CB2170(Panel_140CB2170* pPanel, Event_140CB2170* pEvent)
{
    if (pEvent->nCategory == sub_00000001400649B0(g_00000001417422B9, 0xAF63FA4C86021F86ULL)
        && pEvent->nName == sub_00000001400649B0(g_00000001417430C9, 0xAF63F94C86021DD3ULL))
    {
        sub_0000000140CB2240(pPanel);
    }
    else if (pEvent->nCategory == sub_00000001400649B0(g_00000001417177B1, 0xAF640E4C86024182ULL)
        && pEvent->nName == sub_00000001400649B0(g_0000000141720D29, 0xAF640F4C86024335ULL))
    {
        Block_140CB2170* pBlock = &pPanel->pSettings->tBlock;
        if (pBlock->bEnabled)
            sub_000000014010D180(g_0000000141EF6918, 0xE05A46C897A3ADA6ULL, pBlock);
    }
    sub_0000000140692AC0(pPanel, pEvent);
}
