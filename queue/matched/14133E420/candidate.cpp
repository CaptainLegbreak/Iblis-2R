// 0x000000014133E420  forwards a value to the owner's handler when its settings enable it

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct Settings_14133E420
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179
};
struct Owner_14133E420
{
    char pad000[0xE8];
    Settings_14133E420* pSettings;          // 0xE8
    char pad0F0[0x1E8 - 0xF0];
    void* pHandler;                         // 0x1E8
};

void sub_000000014133F590(Owner_14133E420* pOwner, void* pValue, int nFlags);   // 0x000000014133F590

// 0x000000014133E420
void sub_000000014133E420(Owner_14133E420* pOwner, void* pValue)
{
    Settings_14133E420* pSettings = pOwner->pSettings;
    if (pSettings && (bool)((pSettings->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    if (pOwner->pSettings->bEnabled && pOwner->pHandler)
        sub_000000014133F590(pOwner, pValue, 0);
}
