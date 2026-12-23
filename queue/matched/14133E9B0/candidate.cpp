extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct Settings_14133E9B0
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179
};

// Reads the settings after the debug owner-thread check.
inline Settings_14133E9B0* CheckedSettings_14133E9B0(Settings_14133E9B0* const& pSettings)
{
    if (pSettings && (bool)((pSettings->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    return pSettings;
}

struct Owner_14133E9B0
{
    char pad000[0xE8];
    Settings_14133E9B0* pSettings;          // 0xE8
    char pad0F0[8];
    Settings_14133E9B0* pLocalSettings;     // 0xF8
    char pad100[0x268 - 0x100];
    char tQueue[8];                         // 0x268
};

struct String_140035890;
struct Array_14005CE20
{
    void Append(const String_140035890& tValue);   // 0x00000001400B0BF0
};

// Queues the value when both the local and the owner's settings enable it.
// 0x000000014133E9B0
void sub_000000014133E9B0(Owner_14133E9B0* pOwner, void* pValue)
{
    if (CheckedSettings_14133E9B0(pOwner->pLocalSettings)->bEnabled
        && CheckedSettings_14133E9B0(pOwner->pSettings)->bEnabled)
        ((Array_14005CE20*)(pOwner->tQueue))->Append(*(const String_140035890*)pValue);
}
