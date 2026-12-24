extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct Settings_1412B7EF0
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179
};

// Reads the settings after the debug owner-thread check.
inline Settings_1412B7EF0* CheckedSettings_1412B7EF0(Settings_1412B7EF0* const& pSettings)
{
    if (pSettings && (bool)((pSettings->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    return pSettings;
}

struct Owner_1412B7EF0
{
    char pad000[0xE8];
    Settings_1412B7EF0* pSettings;          // 0xE8
    char pad0F0[8];
    Settings_1412B7EF0* pLocalSettings;     // 0xF8
    char pad100[0x268 - 0x100];
    char tQueue[8];                         // 0x268
};

struct String_1400357E0;
struct Array_14005CE30
{
    void Append(const String_1400357E0& tValue);   // 0x000000014009FDE0
};

// Queues the value when both the local and the owner's settings enable it.
// 0x00000001412B7EF0
void sub_00000001412B7EF0(Owner_1412B7EF0* pOwner, void* pValue)
{
    if (CheckedSettings_1412B7EF0(pOwner->pLocalSettings)->bEnabled
        && CheckedSettings_1412B7EF0(pOwner->pSettings)->bEnabled)
        ((Array_14005CE30*)(pOwner->tQueue))->Append(*(const String_1400357E0*)pValue);
}
