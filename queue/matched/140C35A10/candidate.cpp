
// 0x14005FAB0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14005FAB0 { namespace {
// FNV-1a over a NUL-terminated string, continuing from the given hash.

// 0x000000014005FAB0
__declspec(noinline) unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
} }
// 0x0000000140C35A10  panel event handler: one event pair runs the panel's own handler, another
// forwards a settings block to the UI when its flag is set; every event then goes to the base handler.

struct Event_140C35A10
{
    unsigned long long nCategory;   // 0x00
    unsigned long long nName;       // 0x08
};

struct Block_140C35A10
{
    int nValue;                     // 0x00
    bool bEnabled;                  // 0x04
};

struct Settings_140C35A10
{
    char pad0x00[0x12E4];
    Block_140C35A10 tBlock;         // 0x12E4
};

struct Panel_140C35A10
{
    char pad0x00[0x210];
    Settings_140C35A10* pSettings;  // 0x210
};

extern const char g_0000000141655669[];   // 0x0000000141655669
extern const char g_0000000141656479[];   // 0x0000000141656479
extern const char g_000000014162B9E9[];   // 0x000000014162B9E9
extern const char g_0000000141634AA9[];   // 0x0000000141634AA9
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

__forceinline unsigned long long call_14005FAB0(const char* a0, unsigned long long a1) { return (unsigned long long)callee_14005FAB0::sub_000000014005FAB0(a0, a1); }
void sub_00000001400EDDC0(void* pTarget, unsigned long long nHash, void* pData);   // 0x00000001400EDDC0
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140622F30(Panel_140C35A10* pPanel, Event_140C35A10* pEvent);   // 0x0000000140622F30
void sub_0000000140C35AE0(Panel_140C35A10* pPanel);   // 0x0000000140C35AE0

// 0x0000000140C35A10
void sub_0000000140C35A10(Panel_140C35A10* pPanel, Event_140C35A10* pEvent)
{
    if (pEvent->nCategory == call_14005FAB0(g_0000000141655669, 0xAF63FA4C86021F86ULL)
        && pEvent->nName == call_14005FAB0(g_0000000141656479, 0xAF63F94C86021DD3ULL))
    {
        sub_0000000140C35AE0(pPanel);
    }
    else if (pEvent->nCategory == call_14005FAB0(g_000000014162B9E9, 0xAF640E4C86024182ULL)
        && pEvent->nName == call_14005FAB0(g_0000000141634AA9, 0xAF640F4C86024335ULL))
    {
        Block_140C35A10* pBlock = &pPanel->pSettings->tBlock;
        if (pBlock->bEnabled)
            sub_00000001400EDDC0(g_0000000141E076B0, 0xE05A46C897A3ADA6ULL, pBlock);
    }
    sub_0000000140622F30(pPanel, pEvent);
}
